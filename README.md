# ESP32 4-Key BLE Macro Pad

DOIT ESP32 DevKit V1(30핀)이랑 Cherry MX 스위치 4개로 만든 블루투스 매크로 키패드입니다.
배선하기 편하게 보드를 핀 위로 뒤집어서(pins-up) 얹고, USB 전원으로 씁니다.

## 부품

- DOIT ESP32 DevKit V1 (30핀, 51.4–52.0 × 27.9–28.5mm)
- Cherry MX 호환 스위치 4개
- M3 나사 4개 (상판 고정), M3 × 5~6mm 2개 (후면 클램프)

## 핀맵

`INPUT_PULLUP`이라 스위치는 각 GPIO랑 GND 사이에 물립니다.

- GPIO 13: Delete
- GPIO 12: Space (부팅할 때 누르고 있으면 안 됨 — MTDI 스트래핑 핀)
- GPIO 14: Right Arrow
- GPIO 27: Left Arrow

## 케이스 (STL)

- [`esp32_4key_bottom.stl`](hardware/stl/esp32_4key_bottom.stl) — 하단 v14 (79×50×20mm, 16세그먼트 USB-C 라운드 컷아웃, 보스 9.0mm 정렬)
- [`esp32_clamp.stl`](hardware/stl/esp32_clamp.stl) — 평판 클램프 v13 (47.5×43×2mm, 어느 면으로나 출력 가능, 보스 X=+19.5/Y=±18.5)
- [`esp32_4key_top_v4.stl`](hardware/stl/esp32_4key_top_v4.stl) — 상판 (79×50×4mm, v4 그대로 호환)

PLA/PETG, 레이어 0.2mm, 벽 3, 인필 20~30%, 서포트 없이 출력했습니다.

## 펌웨어

[`firmware/esp32_4key_ble_keyboard.ino`](firmware/esp32_4key_ble_keyboard.ino)

Arduino에서 `DOIT ESP32 DEVKIT V1` 잡고 `ESP32-BLE-Keyboard`, `NimBLE-Arduino` 깔아서 올리면 됩니다. BLE 이름은 `ESP32_4Key_Pad`.
디바운스 12ms, 재연결 유예 150ms, TX 파워 P9로 넣어놨습니다.

## 수정 기록

- v7: 핀 상향으로 구조 변경, BOOT/EN 구멍 열기
- v9: 하단 2.5mm 높임, 클램프 끝단에 타이바 추가, 벽 여유 1mm로 늘림
- v10: USB-C 구멍 라운드(R2.0), 클램프 암 안쪽으로 0.6mm 당김, 보스 X=+9.5로 이동
- v11: 뒤쪽 핀 간섭 피하려고 클램프 보스를 PCB 바깥 뒤(X=+19.5)로 빼고, 두께 2.0mm로 줄임
- v12: 선반 6.0mm / 하단 높이 18.0mm까지 낮춤
- v13: 클램프 돌출 패드 제거해서 완전 평판 2.0mm로 바꾸고, 하단 높이 20.0mm로 맞춤(핀 위 여유 3.9mm)
- v14: USB-C 구멍 계단 현상 없애고 연속 곡면(16세그먼트 R2.0)으로 변경, 후면 보스 높이를 가이드 벽(9.0mm)과 맞춤

치수 기록 원본은 [`docs/esp32_4key_keyboard_v14.json`](docs/esp32_4key_keyboard_v14.json)에 있습니다.

## 라이선스

이 저장소의 모든 STL 파일과 소스코드는 **판매(상업적 이용), 수정, 재배포가 금지**됩니다. 자세한 조건은 [`LICENSE`](LICENSE)를 확인해 주세요.
