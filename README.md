# ESP32 4-Key BLE Macro Pad (v10)

![ESP32](https://img.shields.io/badge/MCU-ESP32_DevKit_V1_(30--pin)-E7352C?style=flat-square&logo=espressif)
![BLE](https://img.shields.io/badge/BLE-NimBLE-0082FC?style=flat-square&logo=bluetooth)
![Firmware](https://img.shields.io/badge/Firmware-Arduino_C%2B%2B-00979D?style=flat-square&logo=arduino)
![3D Print](https://img.shields.io/badge/Enclosure-FDM_Support--Free-4B5563?style=flat-square)

**DOIT ESP32 DevKit V1(30-pin, 핀 상향 장착)** 과 **Cherry MX 호환 스위치 4개**로 제작한 유선 전원 기반 블루투스(NimBLE) 매크로 키패드입니다.
직접 설계한 3D 프린팅 케이스(`v4 → v7 → v8 → v9 → v10` 반복 개선)와 안정성을 보강한 Arduino/NimBLE 펌웨어를 함께 정리했습니다.

---

## 주요 특징

- **핀 상향(Pins-UP) 실장 구조**: 30개 상향 핀을 완전 개방해 직접 배선 가능하며, 핀 끝 ~ 상판 배선 여유 **10.9 mm** 확보
- **균일 가압 U-포크 클램프**: 후면 무핀 구간(`X=+9.5, Y=±18.5 mm`) 2점 M3 체결 + 선단 타이바로 캔틸레버 휨 방지
- **서포트 불필요(Support-Free) 3D 출력**: 3개 부품 모두 watertight 메쉬 검증 완료
- **BLE 연결 안정화 펌웨어**: NimBLE 최대 TX 출력(`ESP_PWR_LVL_P9`), 12 ms 디바운스, 150 ms 재연결 유예, 연결 해제 시 상태 초기화, 6 ms 리포트 간격

---

## 하드웨어 & 핀맵

- **보드**: DOIT ESP32 DevKit V1 (30-pin, `51.4–52.0 × 27.9–28.5 × 1.6 mm`, 핀 상향 장착)
- **스위치**: Cherry MX 호환 기계식 스위치 × 4 (1.5 mm 플레이트, `INPUT_PULLUP` Active-LOW → `GPIO ↔ GND`)
- **체결 부속**:
  - 상판 ↔ 하단 코너: `M3` × 4 (`(±34.0, ±18.5) mm`, 파일럿 홀 Ø 2.7 mm)
  - 클램프 ↔ 후면 보스: `M3 × 5~6 mm` × 2 (`(+9.5, ±18.5) mm`, 파일럿 홀 Ø 2.7 mm / 관통 홀 Ø 3.4 mm)
- **전원**: USB 케이블 상시 전원 (`BLE Device Name: ESP32_4Key_Pad`)

| Key Index | GPIO | 키 상수 | 동작 | 비고 |
| :---: | :---: | :---: | :---: | :--- |
| 0 | `GPIO 13` | `KEY_DELETE` | Delete | — |
| 1 | `GPIO 12` | `' '` | Space | **부팅 시 누르지 말 것** (ESP32 `MTDI` 스트래핑 핀) |
| 2 | `GPIO 14` | `KEY_RIGHT_ARROW` | Right Arrow | — |
| 3 | `GPIO 27` | `KEY_LEFT_ARROW` | Left Arrow | — |

---

## 3D 프린팅 케이스 (STL)

GitHub에서 각 `.stl` 파일을 클릭하면 **웹 브라우저 3D 미리보기**로 확인할 수 있습니다.

| 파일 | 역할 | 크기 (mm) | 삼각형 수 | 부피 | 출력 안내 |
| :--- | :--- | :---: | :---: | :---: | :--- |
| [`esp32_4key_bottom_v10.stl`](hardware/stl/esp32_4key_bottom_v10.stl) | 하단 케이스 (`v10`, USB-C 라운딩) | `79.0 × 50.0 × 27.5` | 15,908 | 30.97 cm³ | `Z=0` 바닥 평면 출력, 서포트 불필요 |
| [`esp32_clamp_frame_v10.stl`](hardware/stl/esp32_clamp_frame_v10.stl) | 고정 프레임 (`v10`, 핀/듀폰 여유 0.83 mm) | `38.5 × 43.0 × 3.8` | 608 | 1.09 cm³ | `Z=0` 바닥·가압 패드 상향 출력, 장착 시 뒤집어 체결 |
| [`esp32_4key_top_v4.stl`](hardware/stl/esp32_4key_top_v4.stl) | 상판 MX 스위치 플레이트 (`v4` 호환) | `79.0 × 50.0 × 4.0` | 1,676 | 5.42 cm³ | 1.5 mm MX 스위치 장착부, 코너 M3 4홀 |

**권장 출력 설정**: `PLA` 또는 `PETG` · 레이어 높이 `0.2 mm` · 벽(Perimeter) `3` · 인필 `20–30%` · 서포트 `OFF`

---

## 기구 설계 반복 개선 이력

- **`v7` (핀 상향 구조 전환)**
  - 하단 공간 4.0 mm 확보(뒤집힌 WROOM-32 실드 3.2 mm·USB·납땜부 수용), 포켓 `52.8 × 29.2 mm`
  - 전면 `BOOT`/`EN` 접근 구멍 Ø 5.0 mm 100% 개방 (`(-33.0, ±7.9) mm`, `R3.1 mm` 여유 컷아웃)
- **`v8 → v9` (강성 · 조립 공차 개선)**
  - 하단 높이 `25.0 → 27.5 mm` (+2.5 mm, 핀 끝 ~ 상판 배선 여유 `8.4 → 10.9 mm`)
  - 클램프 벽면 여유 `0.5 → 1.0 mm` (후면 바 폭 `±22.0 → ±21.5 mm`, FDM 코끼리발 간섭 예방)
  - 전방 트윈 암 선단에 `2.0 mm` 타이바 추가(`X=-26.0..-24.0, Y=-11.2..+11.2 mm`)로 캔틸레버 휨 방지
- **`v9 → v10` (마감 · 호환성 개선)**
  - USB-C 컷아웃을 직사각형(`11.0 × 6.0 mm`)에서 라운드 필 형태(`11.2 × 6.0 mm`, `R2.0 mm`)로 변경
  - 클램프 암 외곽 `Y=±11.2 → ±10.6 mm`로 안쪽 이동 (핀헤더/듀폰 하우징 `±11.43 mm`까지 `0.83 mm` 여유 확보)
  - 후면 클램프 보스 `X=+9.0 → +9.5 mm`로 후방 이동 (클론 보드 핀 간섭 여유 추가)

---

## 펌웨어 빌드 및 업로드

소스: [`firmware/esp32_4key_ble_keyboard.ino`](firmware/esp32_4key_ble_keyboard.ino)

1. Arduino IDE(또는 PlatformIO)에서 **DOIT ESP32 DEVKIT V1** 보드 선택
2. 필수 라이브러리 설치:
   - `ESP32-BLE-Keyboard` (`#define USE_NIMBLE` 사용)
   - `NimBLE-Arduino`
3. 주요 설정값:
   - 시리얼 보드레이트: `115200`
   - TX 출력: `ESP_PWR_LVL_P9`
   - `bleKeyboard.setDelay(6)` / `debounceMs = 12` / `reconnectGraceMs = 150`
   - `idle delay = 25 ms` / `active delay = 2 ms`

---

## 저장소 구성

```text
esp32-4key-ble-macropad/
├── README.md
├── firmware/
│   └── esp32_4key_ble_keyboard.ino
├── hardware/
│   └── stl/
│       ├── esp32_4key_bottom_v10.stl
│       ├── esp32_clamp_frame_v10.stl
│       └── esp32_4key_top_v4.stl
└── docs/
    └── esp32_4key_keyboard_v10.json
```

전체 설계 스펙 원본 데이터는 [`docs/esp32_4key_keyboard_v10.json`](docs/esp32_4key_keyboard_v10.json)에 정리되어 있습니다.
