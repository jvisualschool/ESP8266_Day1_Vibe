# 🚀 Vibe Hello: ESP8266 Day 1 Project

[![PlatformIO](https://img.shields.io/badge/PlatformIO-Compatible-orange.svg)](https://platformio.org)
[![Framework](https://img.shields.io/badge/Framework-Arduino-blue.svg)](https://www.arduino.cc/)
[![Hardware](https://img.shields.io/badge/Hardware-ESP8266-brightgreen.svg)](https://www.espressif.com/en/products/socs/esp8266)

**Vibe Hello**는 ESP8266과 I2C OLED 디스플레이를 활용한 "Vibe Coding" 시리즈의 첫 번째 프로젝트입니다. 하드웨어 아키텍처 이해부터 실전 대시보드 구현까지의 과정을 담고 있습니다.

---

## 📸 Preview

![ESP8266 Setup](./screenshot/screenshot1_slim.webp)
_Page 1: Welcome Screen_

![System Info](./screenshot/screenshot2_slim.webp)
_Page 2: Real-time System Information_

---

## 🌐 Web Simulation

보드가 없어도 웹 브라우저에서 실제 동작을 미리 볼 수 있습니다:
- [Virtual OLED Preview](./preview.html) - 고해상도 시뮬레이션 지원 (1024x512)

---

## ✨ 주요 기능 (Key Features)

- **Multi-page Dashboard**: 3초 간격의 웰컴 페이지와 6초 간격의 시스템 정보 페이지 자동 전환.
- **Real-time Monitoring**: CPU 주파수, 가용 RAM(Heap), Chip ID, 업타임 실시간 표시.
- **Perfect Sync**: 칩의 부트 로더 속도(74,880 bps)와 시리얼 통신 속도를 맞추어 완벽한 부트 로그 관찰 가능.
- **I2C Optimized**: 자동 스캐닝을 통해 최적화된 SDA/SCL 핀 설정 및 128x64 고해상도 출력.

---

## 🛠 하드웨어 구성 (Hardware)

- **Controller**: NodeMCU (ESP8266EX)
- **Display**: 0.96" I2C OLED (SSD1306, 128x64 resolution)
- **Wiring**:
  - SDA -> GPIO 14 (D5)
  - SCL -> GPIO 12 (D6)
  - VCC -> 3.3V
  - GND -> GND

---

## 🚀 시작하기 (Getting Started)

이 프로젝트는 **PlatformIO**를 사용하여 개발되었습니다.

### 1. 프로젝트 복사 및 빌드

```bash
# 빌드 (Compile)
pio run
```

### 2. 보드에 업로드

```bash
# 업로드 (Upload)
pio run -t upload
```

### 3. 시리얼 모니터 확인

부팅 메시지를 보려면 보드의 RST 버튼을 누르세요.

```bash
# 모니터링 (Serial Monitor)
pio device monitor
```

---

## 📚 학습 기록 (Learning Journal)

오늘의 고군분투와 학습 내용은 다음 문서에서 확인하실 수 있습니다:

- [Day 1 상세 리뷰 (Architecture & Q&A)](./ESP8266_Day1_Review.md)

---

## 👤 Author

- **Jinho Jung** (@jinhojung)
- _Vibe Coding Series - Day 1_

---

© 2026 Jinho Jung. All rights reserved.
