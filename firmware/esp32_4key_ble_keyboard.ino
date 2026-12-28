#define USE_NIMBLE
#include <BleKeyboard.h>
#include <NimBLEDevice.h>

BleKeyboard bleKeyboard("ESP32_4Key_Pad", "DIY", 100);

const int buttonPins[4] = {13, 12, 14, 27};
const uint8_t keyMap[4] = {
  KEY_DELETE,       // GPIO 13: Delete
  ' ',              // GPIO 12: 스페이스바 (부팅 시 누르지 말 것)
  KEY_RIGHT_ARROW,  // GPIO 14: 오른쪽 방향키
  KEY_LEFT_ARROW    // GPIO 27: 왼쪽 방향키
};

bool lastReading[4] = {HIGH, HIGH, HIGH, HIGH};
bool stableState[4] = {HIGH, HIGH, HIGH, HIGH};
bool keyHeld[4] = {false, false, false, false};
unsigned long lastEdgeTime[4] = {0, 0, 0, 0};

const unsigned long debounceMs = 12;
const unsigned long reconnectGraceMs = 150;

bool wasConnected = false;
unsigned long connectedAt = 0;

void resetKeyStates(bool releaseBle) {
  if (releaseBle && bleKeyboard.isConnected()) {
    bleKeyboard.releaseAll();
  }
  for (int i = 0; i < 4; i++) {
    lastReading[i] = HIGH;
    stableState[i] = HIGH;
    keyHeld[i] = false;
    lastEdgeTime[i] = 0;
  }
}

void applyTxPowerP9() {
#if defined(ESP_PWR_LVL_P9)
  NimBLEDevice::setPower(ESP_PWR_LVL_P9);
#endif
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  // 리포트 누락을 줄이기 위해 과도한 단축(1~2ms) 대신 여유값 사용
  bleKeyboard.setDelay(6);
  bleKeyboard.begin();
  applyTxPowerP9();

  Serial.println("[BOOT] BLE Keyboard ready (TX: P9, cable-powered)");
}

void loop() {
  bool connected = bleKeyboard.isConnected();

  if (!connected) {
    if (wasConnected) {
      Serial.println("[BLE] Disconnected -> releaseAll & reset");
      resetKeyStates(false);
      wasConnected = false;
    }
    delay(25);
    return;
  }

  if (!wasConnected) {
    wasConnected = true;
    connectedAt = millis();
    resetKeyStates(false);
    applyTxPowerP9();
    Serial.println("[BLE] Connected (TX: P9) -> grace period");
  }

  unsigned long now = millis();

  // 연결 직후 핸드셰이크가 끝나기 전 키 리포트가 섞이는 것 방지
  if (now - connectedAt < reconnectGraceMs) {
    delay(5);
    return;
  }

  for (int i = 0; i < 4; i++) {
    bool reading = digitalRead(buttonPins[i]);

    if (reading != lastReading[i]) {
      lastEdgeTime[i] = now;
      lastReading[i] = reading;
    }

    if ((now - lastEdgeTime[i]) >= debounceMs && reading != stableState[i]) {
      stableState[i] = reading;

      if (stableState[i] == LOW && !keyHeld[i]) {
        bleKeyboard.press(keyMap[i]);
        keyHeld[i] = true;
      } else if (stableState[i] == HIGH && keyHeld[i]) {
        bleKeyboard.release(keyMap[i]);
        keyHeld[i] = false;
      }
    }
  }

  delay(2); // NimBLE/FreeRTOS 태스크에 CPU 양보
}
