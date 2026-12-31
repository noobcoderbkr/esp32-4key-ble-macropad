/*
 * FOUR — ESP32 4-Key BLE Macro Pad (Single-file Arduino IDE sketch)
 * Copyright © 2026 noobcoderbkr. All rights reserved.
 *
 * Web Configurator: https://noobcoderbkr.github.io/esp32-4key-ble-macropad/
 *
 * Arduino IDE settings:
 * - Board:   DOIT ESP32 DEVKIT V1
 * - Core:    esp32 by Espressif Systems 2.0.17 (PlatformIO: espressif32@6.10.0)
 * - Library: NimBLE-Arduino 1.4.3 (Apache License 2.0)
 *   (Do NOT install ESP32-BLE-Keyboard.)
 *
 * Keys (USB port on the left): 1=GPIO13, 2=GPIO12, 3=GPIO14, 4=GPIO27
 * Default layout: Delete, Space, Right, Left
 * Setup mode: Hold keys 1 & 4 while powering on (or pressing EN), release after ~1 s.
 */

#include <Arduino.h>
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>
#include <Preferences.h>
#include <esp_system.h>
#include <stdint.h>
#include <string.h>

namespace four {

// ===== Key Mapping & Wire Protocol (20-byte Snapshot) =====
struct Key { uint8_t usage, modifiers; };
struct Mapping { uint8_t version; Key keys[4]; };
static_assert(sizeof(Mapping)==9, "wire format");
constexpr Mapping defaults = {1, {{76,0},{44,0},{79,0},{80,0}}};
constexpr uint8_t mediaFirst=192, mediaLast=198;

inline bool valid(const Mapping &m) {
    if(m.version != 1) return false;
    for (const Key &key : m.keys) {
        if (key.modifiers > 15) return false;
        if (key.usage>=mediaFirst && key.usage<=mediaLast) {
            if (key.modifiers) return false;
        } else if (key.usage && !(key.usage>=4 && key.usage<=101) &&
                   !(key.usage>=104 && key.usage<=115) && key.usage!=144 && key.usage!=145) return false;
    }
    return true;
}

struct Reports { uint8_t keyboard[8]; uint8_t media; };
inline Reports reports(const Mapping &m, uint8_t held) {
    Reports out = {};
    uint8_t end = 2;
    for(uint8_t i=0;i<4;i++) {
        if(!(held & (1<<i))) continue;
        const Key key = m.keys[i];
        if(key.usage>=mediaFirst && key.usage<=mediaLast) {
            out.media |= uint8_t(1u << (key.usage-mediaFirst));
            continue;
        }
        out.keyboard[0] |= key.modifiers;
        if(key.usage && !memchr(out.keyboard+2,key.usage,end-2))
            out.keyboard[end++] = key.usage;
    }
    return out;
}

enum Status : uint8_t { Ready, Pending, Saved, StorageError, WrongKey, Expired, Invalid };
struct Snapshot {
    Mapping active;
    uint8_t status, challenge, progress;
    Key staged[4];
};
static_assert(sizeof(Snapshot)==20, "fits ATT MTU 23");
inline uint8_t nextKey(const Snapshot &s) {
    return (s.challenge >> (2*s.progress)) & 3;
}

// ===== Device State & BLE Config Service =====
constexpr int pins[] = {13,12,14,27};
constexpr int statusLed = 2; // DOIT ESP32 DevKit V1 onboard blue LED
constexpr char serviceId[] = "3bfad500-b80c-442a-a751-a5d26c663420";
constexpr char configId[]  = "3bfad501-b80c-442a-a751-a5d26c663420";
constexpr uint32_t confirmMs=30000, modeMs=180000;
Snapshot state={defaults,Ready,0,0,{}};
uint32_t proposedAt=0, modeStarted=0, savedAt=0;
portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
bool configuring=false;
volatile bool linked=false;
volatile uint32_t session=0;
NimBLECharacteristic *keyboard=nullptr, *media=nullptr;
uint8_t raw=0,stable=0;
uint32_t edge[4]={};
Preferences prefs;
bool storage=false;

uint8_t readPins(){
    uint8_t out=0;
    for(int i=0;i<4;i++) if(digitalRead(pins[i])==LOW) out|=1<<i;
    return out;
}
uint8_t scan(uint32_t now){
    const uint8_t current=readPins(), old=stable;
    for(int i=0;i<4;i++){
        const uint8_t bit=1<<i;
        if((raw^current)&bit) edge[i]=now;
        if(now-edge[i]>=12) stable=(stable&~bit)|(current&bit);
    }
    raw=current;
    return stable&~old;
}
void clearStage(uint8_t status){
    state.status=status; state.progress=0; state.challenge=0;
    memset(state.staged,0,sizeof state.staged);
}
class ServerEvents final : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer*) override {
        session++; linked=true;
        Serial.printf("BLE connected (mode=%s, session=%lu)\n", configuring?"SETUP":"HID", (unsigned long)session);
    }
    void onDisconnect(NimBLEServer*) override {
        linked=false;
        portENTER_CRITICAL(&lock);
        if(state.status==Pending) clearStage(Ready);
        portEXIT_CRITICAL(&lock);
        Serial.println("BLE disconnected -> advertising resumed");
    }
};
// Only the separate setup identity advertises this characteristic. The browser
// can propose one complete map, never a keystroke. Only physical presses commit.
class ConfigEvents final : public NimBLECharacteristicCallbacks {
    void onRead(NimBLECharacteristic* ch) override {
        portENTER_CRITICAL(&lock);
        Snapshot copy=state;
        portEXIT_CRITICAL(&lock);
        ch->setValue(reinterpret_cast<uint8_t*>(&copy),sizeof copy);
    }
    void onWrite(NimBLECharacteristic* ch) override {
        std::string packet=ch->getValue();
        Mapping next={};
        bool cancel=packet.size()==1 && packet[0]==0;
        if(packet.size()==sizeof next) memcpy(&next,packet.data(),sizeof next);
        const uint8_t challenge=esp_random()&255;
        uint32_t now=millis();
        portENTER_CRITICAL(&lock);
        if(state.status!=Saved && !saving){
            if(cancel) clearStage(Ready);
            else if(state.status!=Pending){
                if(!valid(next)) clearStage(Invalid);
                else {
                    clearStage(Pending);
                    memcpy(state.staged,next.keys,sizeof next.keys);
                    state.challenge=challenge;
                    proposedAt=now;
                }
            }
        }
        portEXIT_CRITICAL(&lock);
    }
public:
    static bool saving;
};
bool ConfigEvents::saving=false;

void configure(uint32_t now,uint8_t pressed){
    Mapping next={};
    bool commit=false;
    portENTER_CRITICAL(&lock);
    // A BLE write may have arrived after this scan's timestamp.
    if(state.status==Pending && int32_t(now-proposedAt)>=0){
        if(now-proposedAt>confirmMs) clearStage(Expired);
        else if(pressed && now-proposedAt>150 && linked){
            if(stable!=(1<<nextKey(state))) clearStage(WrongKey);
            else if(++state.progress==4){
                next.version=1; memcpy(next.keys,state.staged,sizeof next.keys);
                ConfigEvents::saving=commit=true;
            }
        }
    }
    bool done=state.status==Saved, waiting=state.status==Pending;
    portEXIT_CRITICAL(&lock);
    if(commit){
        Mapping check={};
        bool ok=storage && valid(next) &&
            prefs.putBytes("map",&next,sizeof next)==sizeof next &&
            prefs.getBytes("map",&check,sizeof check)==sizeof check &&
            !memcmp(&check,&next,sizeof next);
        portENTER_CRITICAL(&lock);
        if(ok) state.active=check;
        clearStage(ok?Saved:StorageError);
        ConfigEvents::saving=false;
        portEXIT_CRITICAL(&lock);
        if(ok) savedAt=now;
    }else if((done && now-savedAt>=4500) || (!waiting && !done && now-modeStarted>modeMs)){
        Serial.println(done?"Save complete -> restarting into HID mode":"Setup mode timeout -> restarting");
        ESP.restart();
    }
}

// Report 1: modifiers, reserved, six keyboard usages. Report 2: consumer bitmap.
uint8_t descriptor[]={
    0x05,1,0x09,6,0xa1,1,0x85,1,0x05,7,0x19,0xe0,0x29,0xe7,
    0x15,0,0x25,1,0x75,1,0x95,8,0x81,2,0x95,1,0x75,8,0x81,1,
    0x95,5,0x75,1,0x05,8,0x19,1,0x29,5,0x91,2,0x95,1,0x75,3,0x91,1,
    0x95,6,0x75,8,0x15,0,0x26,0x91,0,0x05,7,0x19,0,0x2a,0x91,0,0x81,0,0xc0,
    0x05,0x0c,0x09,1,0xa1,1,0x85,2,0x15,0,0x25,1,0x75,1,0x95,7,
    0x09,0xcd,0x09,0xb5,0x09,0xb6,0x09,0xe2,0x09,0xe9,0x09,0xea,0x09,0xb7,
    0x81,2,0x95,1,0x81,1,0xc0
};

void begin(){
    Serial.begin(115200);
    pinMode(statusLed, OUTPUT);
    digitalWrite(statusLed, LOW);
    for(int pin:pins) pinMode(pin,INPUT_PULLUP);
    delay(40);
    const uint8_t initPins=readPins();
    Serial.printf("FOUR boot: pins=0x%X (K1=%d K2=%d K3=%d K4=%d)\n",
        initPins, !!(initPins&1), !!(initPins&2), !!(initPins&4), !!(initPins&8));
    // Require holding keys 1 & 4 (bitmask 9) for ~450 ms while tolerating brief switch bounce (<=60 ms).
    if(initPins==9){
        uint32_t startHold=millis(), lastMatch=startHold;
        while(millis()-startHold<450){
            uint8_t p=readPins();
            if(p==9){
                lastMatch=millis();
            }else if(millis()-lastMatch>60){
                Serial.printf("Setup hold aborted (bounce/release >60ms, pins=0x%X)\n", p);
                break;
            }
            delay(10);
        }
        configuring=(millis()-lastMatch<=60);
    }
    Serial.printf("FOUR mode selected: %s\n", configuring?"SETUP (FOUR Setup)":"HID (ESP32_4Key_Pad)");
    // Ignore boot keys until released (capped at 10 s so a stuck switch never hangs BLE startup).
    uint32_t waitStart=millis();
    while(readPins()){
        if(millis()-waitStart>10000){
            Serial.printf("WARNING: key still held LOW after 10s, pins=0x%X (check switch/wiring)\n", readPins());
            break;
        }
        delay(10);
    }
    storage=prefs.begin("four",false);
    Mapping stored={};
    if(storage && prefs.getBytesLength("map")==sizeof stored &&
       prefs.getBytes("map",&stored,sizeof stored)==sizeof stored && valid(stored)) state.active=stored;
    if(configuring){
        // A separate, locally administered base MAC prevents the OS from
        // reusing the HID service cache or claiming the configuration connection.
        uint8_t mac[6];
        if(esp_efuse_mac_get_default(mac)!=ESP_OK) ESP.restart();
        mac[0]=(mac[0]|2)&0xfe; mac[3]^=0x40;
        if(esp_base_mac_addr_set(mac)!=ESP_OK) ESP.restart();
        Serial.printf("FOUR Setup MAC base: %02X:%02X:%02X:%02X:%02X:%02X\n",
            mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
    }
    NimBLEDevice::init(configuring?"FOUR Setup":"ESP32_4Key_Pad");
    NimBLEDevice::setPower(ESP_PWR_LVL_P9);
    auto *server=NimBLEDevice::createServer();
    server->setCallbacks(new ServerEvents());
    server->advertiseOnDisconnect(true);
    auto *adv=NimBLEDevice::getAdvertising();
    if(configuring){
        auto *service=server->createService(serviceId);
        auto *ch=service->createCharacteristic(configId,NIMBLE_PROPERTY::READ|NIMBLE_PROPERTY::WRITE,20);
        ch->setCallbacks(new ConfigEvents());
        service->start();
        // Primary ADV packet (27/31 B): flags + full 128-bit UUID + short name "FOUR"
        // Scan response (12/31 B): full name "FOUR Setup"
        NimBLEAdvertisementData data,scanData;
        data.setFlags(0x06);
        data.setCompleteServices(NimBLEUUID(serviceId));
        data.setShortName("FOUR");
        scanData.setName("FOUR Setup");
        adv->setAdvertisementData(data);
        adv->setScanResponseData(scanData);
        adv->setScanResponse(true);
        Serial.printf("FOUR Setup advertising: service=%s (blue LED blinking)\n", serviceId);
        Serial.println("Tip: Do NOT pair FOUR Setup in OS Bluetooth settings. Connect from Chrome/Edge web page.");
    }else{
        NimBLEDevice::setSecurityAuth(true,false,true);
        auto *hid=new NimBLEHIDDevice(server);
        keyboard=hid->inputReport(1);
        hid->outputReport(1);
        media=hid->inputReport(2);
        Reports empty={};
        keyboard->setValue(empty.keyboard,8);
        media->setValue(&empty.media,1);
        hid->manufacturer()->setValue("FOUR");
        hid->pnp(1,0,0,0x0100);
        hid->hidInfo(0,2);
        hid->reportMap(descriptor,sizeof descriptor);
        hid->startServices();
        adv->setAppearance(0x03c1); adv->addServiceUUID(hid->hidService()->getUUID());
        adv->setScanResponse(true);
        digitalWrite(statusLed, HIGH); delay(120); digitalWrite(statusLed, LOW);
        Serial.println("FOUR HID");
    }
    adv->start(); modeStarted=millis();
}

void tick(){
    uint32_t now=millis();
    uint8_t pressed=scan(now);
    if(configuring) {
        // Fast blink on onboard blue LED (GPIO2) indicates FOUR Setup mode is active.
        digitalWrite(statusLed, ((now / 150) & 1) ? HIGH : LOW);
        configure(now,pressed); delay(2); return;
    }
    static uint32_t seen=0,connectedAt=0;
    static Reports prev={};
    static bool keyReady=false,mediaReady=false;
    if(!linked){ delay(12);return; }
    if(seen!=session){
        seen=session; connectedAt=now; keyReady=mediaReady=false;
    }
    if(now-connectedAt<150){delay(3);return;}
    Reports out=reports(state.active,stable);
    bool ksub=keyboard->getSubscribedCount()!=0,msub=media->getSubscribedCount()!=0;
    if(ksub && (!keyReady || memcmp(out.keyboard,prev.keyboard,8))){
        keyboard->setValue(out.keyboard,8);keyboard->notify();
    }
    if(msub && (!mediaReady || out.media!=prev.media)){
        media->setValue(&out.media,1);media->notify();
    }
    keyReady=ksub;mediaReady=msub;prev=out;
    delay(2);
}

} // namespace four

void setup() { four::begin(); }
void loop() { four::tick(); }
