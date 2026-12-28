# ESP32 4-Key BLE Macro Pad

DOIT ESP32 DevKit V1(30-pin)과 Cherry MX 스위치 4개로 만든 USB 전원 블루투스(NimBLE) 매크로 키패드입니다.
ESP32를 **핀 상향(Pins-UP)** 으로 눕혀 배선하기 쉽게 설계했고, 케이스는 서포트 없이 출력할 수 있습니다.

최신 케이스·펌웨어 파일은 [v10 릴리스](https://github.com/noobcoderbkr/esp32-4key-ble-macropad/releases/latest)에서 바로 내려받을 수 있습니다.

## 준비물

- **보드**: DOIT ESP32 DevKit V1 (30-pin, `51.4–52.0 × 27.9–28.5 × 1.6 mm`, 핀 상향 장착)
- **스위치**: Cherry MX 호환 스위치 × 4 (1.5 mm 플레이트)
- **나사**: `M3` × 4 (상판–하단 코너), `M3 × 5~6 mm` × 2 (내부 클램프 프레임)
- **전원**: USB 케이블 상시 전원 (`BLE 이름: ESP32_4Key_Pad`)

## 핀맵

스위치는 `INPUT_PULLUP` 방식이라 각 `GPIO`와 `GND` 사이에 연결합니다.

| GPIO | 키 | 비고 |
| :---: | :---: | :--- |
| `13` | `Delete` | |
| `12` | `Space` | **부팅 시 누르지 말 것** (`MTDI` 스트래핑 핀) |
| `14` | `Right Arrow` | |
| `27` | `Left Arrow` | |

## 3D 케이스 (STL)

파일 이름을 누르면 GitHub에서 바로 3D 미리보기로 돌려볼 수 있습니다.

| 파일 | 설명 | 크기 (mm) | 출력 메모 |
| :--- | :--- | :---: | :--- |
| [`esp32_4key_bottom_v10.stl`](hardware/stl/esp32_4key_bottom_v10.stl) | 하단 케이스 | `79.0 × 50.0 × 27.5` | 바닥면(`Z=0`) 아래 |
| [`esp32_clamp_frame_v10.stl`](hardware/stl/esp32_clamp_frame_v10.stl) | 내부 고정 프레임 | `38.5 × 43.0 × 3.8` | 가압 패드 위쪽 출력, 장착 시 뒤집어 나사 2개 체결 |
| [`esp32_4key_top_v4.stl`](hardware/stl/esp32_4key_top_v4.stl) | 상판 스위치 플레이트 (`v4` 호환) | `79.0 × 50.0 × 4.0` | 기존 v4 그대로 사용 가능 |

**권장 출력**: `PLA` 또는 `PETG` · 레이어 `0.2 mm` · 벽 `3` · 인필 `20–30%` · 서포트 없음

## 펌웨어

소스: [`firmware/esp32_4key_ble_keyboard.ino`](firmware/esp32_4key_ble_keyboard.ino)

1. Arduino IDE(또는 PlatformIO)에서 **DOIT ESP32 DEVKIT V1** 선택
2. `ESP32-BLE-Keyboard`, `NimBLE-Arduino` 라이브러리 설치 후 업로드

디바운스 `12 ms`, 재연결 직후 입력 유예 `150 ms`, 리포트 간격 `6 ms`, TX 출력 `ESP_PWR_LVL_P9`로 맞춰 두었고, 연결이 끊기면 키 상태를 초기화합니다.

<details>
<summary>케이스 설계 변경 이력 (v7 → v10)</summary>

- **v7**: 핀 상향 장착 전환, 하단 실드 공간 4.0 mm 확보, `BOOT`/`EN` 접근 구멍(Ø 5.0 mm) 개방
- **v8 → v9**: 하단 높이 `25.0 → 27.5 mm`(배선 여유 `8.4 → 10.9 mm`), 클램프 벽면 여유 `0.5 → 1.0 mm`(코끼리발 간섭 예방), 암 선단 `2.0 mm` 타이바 보강
- **v9 → v10**: USB-C 컷아웃 `R2.0 mm` 라운드 필(`11.2 × 6.0 mm`), 클램프 암 `Y=±11.2 → ±10.6 mm`(핀/듀폰 여유 `0.83 mm`), 후면 보스 `X=+9.0 → +9.5 mm`

</details>

---

세부 치수·메쉬 검증값 등 원본 설계 데이터는 [`docs/esp32_4key_keyboard_v10.json`](docs/esp32_4key_keyboard_v10.json)에 들어 있습니다.
