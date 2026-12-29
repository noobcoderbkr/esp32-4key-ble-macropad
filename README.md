# ESP32 4-Key BLE Macro Pad

DOIT ESP32 DevKit V1(30핀)이랑 Cherry MX 스위치 4개로 만든 블루투스 매크로 키패드입니다.
배선하기 편하게 보드를 핀 위로 뒤집어서(pins-up) 얹고, USB 전원으로 씁니다.

## 부품

- DOIT ESP32 DevKit V1 (30핀, 51.4–52.0 × 27.9–28.5mm)
- Cherry MX 호환 스위치 4개
- M3 나사 4개 (상판 고정), M3 × 5~6mm 2개 (내부 보드 클램프)

## 핀맵

`INPUT_PULLUP`이라 스위치는 각 GPIO랑 GND 사이에 물립니다.

- GPIO 13: Delete
- GPIO 12: Space (부팅할 때 누르고 있으면 안 됨 — MTDI 스트래핑 핀)
- GPIO 14: Right Arrow
- GPIO 27: Left Arrow

## 케이스 (STL)

- [`esp32_4key_bottom.stl`](hardware/stl/esp32_4key_bottom.stl) — 하단 v14 (79×50×20mm, USB-C 라운딩, 보스 9.0mm 플랫)
- [`esp32_clamp.stl`](hardware/stl/esp32_clamp.stl) — 보드 누르는 클램프 v13 (47.5×43×2mm, 가압 패드 뺀 평판)
- [`esp32_4key_top_v4.stl`](hardware/stl/esp32_4key_top_v4.stl) — 상판 (79×50×4mm, v4 그대로 호환)

PLA/PETG, 레이어 0.2mm, 벽 3, 인필 20~30%, 서포트 없이 출력했습니다.

## 펌웨어

[`firmware/esp32_4key_ble_keyboard.ino`](firmware/esp32_4key_ble_keyboard.ino)

Arduino에서 `DOIT ESP32 DEVKIT V1` 잡고 `ESP32-BLE-Keyboard`, `NimBLE-Arduino` 깔아서 올리면 됩니다. BLE 이름은 `ESP32_4Key_Pad`.
디바운스 12ms, 재연결 유예 150ms, TX 파워 P9로 넣어놨습니다.

## 수정 기록

- v7: 핀 상향으로 구조 변경, BOOT/EN 구멍 열기
- v9: 하단 2.5mm 높임, 클램프 끝단에 타이바 추가, 벽 여유 1mm로 늘림
- v10: USB-C 구멍 라운드(R2.0), 클램프 암 안쪽으로 0.6mm 당겨서 듀폰 간섭 뺌, 뒤쪽 보스 0.5mm 뒤로 이동
- v13 (클램프): 가압 패드 빼고 2.0mm 평판 형태로 단순화
- v14 (하단): 높이 20.0mm로 줄이고, USB-C 컷아웃 매끄럽게 다듬음, 보스 높이 9.0mm 맞춤

v10 기준 치수 기록 원본은 [`docs/esp32_4key_keyboard_v10.json`](docs/esp32_4key_keyboard_v10.json)에 있습니다.
