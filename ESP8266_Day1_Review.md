# 📚 Vibe Coding - Day 1 Review

![ESP8266 Pinout](./screenshot/ESP8266_PINOUT.webp)
![OLED Page 1](./screenshot/screenshot1_slim.webp)
![OLED Page 2](./screenshot/screenshot2_slim.webp)

## 0. ESP8266 Specification (우리의 작고 소중한 칩 스펙) 💾

오늘 우리가 다룬 **ESP8266**은 이렇게 생겼지만 아주 강력한 녀석입니다!

| 항목                  | 상세 스펙                           | 비고                                 |
| :-------------------- | :---------------------------------- | :----------------------------------- |
| **Processor**         | L106 32-bit RISC (Tensilica Xtensa) | 작은 고추가 맵다! 32비트 연산 가능   |
| **Clock Speed**       | **80 MHz** (최대 160 MHz 가능)      | 1초에 8천만 번 박동                  |
| **RAM (Memory)**      | **약 80 KB** (User Data RAM)        | 변수와 데이터를 담는 소중한 공간     |
| **Flash (Storage)**   | **4 MB** (NodeMCU 표준)             | 우리가 짠 코드가 저장되는 하드디스크 |
| **Wi-Fi**             | IEEE 802.11 b/g/n (2.4 GHz)         | 인터넷 세상으로 나가는 통로          |
| **GPIO Pin**          | 총 17개 (사용 가능 핀 위주)         | LED, 센서, 버튼을 꽂는 구멍들        |
| **ADC**               | 10-bit ADC (1개)                    | 아날로그 전압 신호를 읽는 눈         |
| **Operating Voltage** | **3.3 V** (중요! 5V는 위험해요)     | 밥은 3.3V로 주어야 합니다            |

---

오늘 정작가님과 함께 진행한 **ESP8266 입문 및 시스템 구축** 과정을 상세히 정리했습니다.

---

## 1. 프로젝트 아키텍처 (The "Vibe" Structure)

오늘 우리가 완성한 개발 환경의 핵심 구조입니다.

> **"Tensilica의 Xtensa 코어를 기반으로 Espressif가 제작한 ESP8266 SoC 위에서, Arduino Framework의 고수준 API로 작성된 코드를 PlatformIO가 관리하는 GCC 툴체인으로 크로스 컴파일하고, esptool을 통해 플래시 메모리에 업로드하는 구조입니다."**

### 핵심 하드웨어 지식

- **SoC (System on Chip)**: ESP8266은 CPU, Wi-Fi, 메모리가 칩 하나에 들어있는 작은 컴퓨터입니다.
- **Clock의 비밀 (PLL)**:
  - 보드에 달린 **26MHz 크리스털**이 물리적인 심장 박동을 만듭니다.
  - 내부 **PLL(Phase Locked Loop)** 회로가 이 박동을 뻥튀기하여 **CPU(80MHz)**와 **Wi-Fi(2.4GHz)**의 기준 주파수를 생성합니다.
  - 이것이 ESP8266이 단 하나의 크리스털로 모든 기능을 수행하는 **가성비의 혁신**입니다.

---

## 2. Development Tool Comparison (The "Which Tool?" Guide)

임베디드 세계에서 ESP8266을 다루는 방법은 여러 가지가 있습니다.

| 도구                 | 특징                     | 장점                                                      | 단점                                                |
| :------------------- | :----------------------- | :-------------------------------------------------------- | :-------------------------------------------------- |
| **Arduino IDE**      | 가장 대중적인 GUI 환경   | 초보자 접근성 최고, 풍부한 예제                           | 라이브러리 버전 관리 어려움, 대규모 프로젝트 부적합 |
| **Arduino CLI**      | 터미널 기반 명령어 도구  | 자동화 편리, 가볍고 빠름                                  | 라이브러리/프로토콜 수동 세팅의 번거로움            |
| **ESP-IDF**          | 에스프레시프 공식 SDK    | 칩의 모든 성능 극한까지 제어                              | 학습 곡선이 매우 높음 (C언어 심화 지식 필수)        |
| **PlatformIO (PIO)** | **현대적인 빌드 시스템** | **강력한 의존성 관리, VS Code 연동, 전문적인 워크플로우** | 초기 설정 개념이 필요함                             |

### 💡 왜 PlatformIO(PIO)를 선택했나요?

정작가님의 **Vibe Coding** 앱 개발을 위해 PIO를 선택한 이유는 다음과 같습니다:

- **자동화된 의존성 관리**: `platformio.ini`에 이름만 적으면 라이브러리를 알아서 다운로드하고 설치합니다.
- **프로페셔널한 구조**: 소스(`src`), 헤더(`include`), 라이브러리(`lib`) 폴더가 명확히 나뉘어 있어 대규모 앱 개발에 유리합니다.
- **버전 관리 최적화**: 어떤 툴체인과 라이브러리를 썼는지 설정 파일에 기록되므로, 나중에도 동일한 환경을 100% 복구할 수 있습니다 (Git 친화적).
- **강력한 기능**: IntelliSense(자동 완성)와 디버깅 기능을 통해 생산성을 극대화합니다.

---

## 3. 소프트웨어 및 개발 도구

- **PlatformIO**: 라이브러리 관리, 빌드, 업로드 등 번거로운 작업을 자동화해주는 스마트한 개발 환경입니다.
- **Framework (Arduino)**: ESP8266 위에서 아두이노 문법(`setup`, `loop`, `digitalWrite`)을 쓸 수 있게 해주는 추상화 계층입니다.
- **Compiler (GCC)**: `xtensa-lx106-elf-gcc`. 인간의 언어를 칩이 이해하는 기계어로 번역합니다.
- **Uploader (esptool.py)**: 빌드된 바이너리를 시리얼 포트를 통해 칩의 플래시 메모리에 굽는 오픈소스 도구입니다.

---

## 4. 실전 트러블슈팅 및 기능 구현

### I2C 장치 찾기 (Smart Pin Scanner)

- 임베디드 보드는 PC(Plug & Play)와 달리 장치가 어디에 연결되었는지 스스로 알 수 없습니다.
- **Smart Scanner** 코드를 짜서 모든 핀 조합을 대조한 결과, 정작가님의 OLED는 **SDA=D5(14), SCL=D6(12)** 에 연결되어 있음을 밝혀냈습니다.

### OLED 디스플레이 (SSD1306)

- **Adafruit GFX**: 그래픽 그리기 도구 (화가 역할)
- **Adafruit SSD1306**: 하드웨어 제어 드라이버 (전시관장 역할)
- **해상도 이슈**: 한 줄씩 비어 보이는 인터레이싱 문제는 해상도를 **128x64**로 정확히 설정(`-D SSD1306_128_64`)하여 해결했습니다. 상단 16px은 노란색, 하단 48px은 파란색 영역입니다.

---

## 5. ESP8266 부트 로그 해독 (Boot Log Decoding) 🕵️‍♂️

부팅 시 74880 bps로 출력되는 메시지는 칩의 건강 상태와 부팅 과정을 보여주는 '진료 기록부'입니다.

### 로그 샘플 및 해석

```text
ets Jan  8 2013, rst cause:2, boot mode:(3,7)
```

- **ets Jan 8 2013**: ROM에 내장된 부트 로더 부품의 제작일 (이 칩의 고유 생일).
- **rst cause**: 리셋 원인입니다.
  - `1`: Power-on (전원 투입)
  - `2`: External Reset (RST 버튼 클릭)
  - `4`: Hardware Watchdog (시스템 다운 시 자동 리셋)
- **boot mode**: 부팅 모드 설정값입니다. 첫 번째 숫자가 `3`이면 Flash 메모리 부팅이 정상임을 뜻합니다.

### 메모리 로드 및 무결성 검사

```text
load 0x4010f000, len 3408, room 16
tail 0
chksum 0xa2
```

- Flash(하드디스크)에 있는 코드를 RAM(메모리)으로 복사하는 과정입니다. **chksum**을 통해 데이터가 깨지지 않았는지 확인합니다.

### RF(무선) 준비 완료

```text
rf cal sector: 1020
rf[112]
```

- Wi-Fi 통신을 위한 주파수 교정(Calibration)이 끝났다는 신호입니다. **이 메시지가 나오면 비로소 우리가 작성한 `setup()` 코드가 시작됩니다.**

---

## 6. PlatformIO CLI Cheat Sheet (필수 명령어 요약) 🛠️

오늘 우리가 가장 많이 사용한 핵심 명령어들입니다. 이것만 알면 CLI 환경도 두렵지 않습니다!

| 단계              | 명령어               | 역할                                                |
| :---------------- | :------------------- | :-------------------------------------------------- |
| **빌드(Compile)** | `pio run`            | 소스 코드를 컴파일하여 `.bin` 파일을 생성합니다.    |
| **업로드(Flash)** | `pio run -t upload`  | 컴파일 후 생성된 파일을 보드에 전송(업로드)합니다.  |
| **모니터(Test)**  | `pio device monitor` | 보드가 보내는 시리얼 로그를 실시간으로 확인합니다.  |
| **청소(Clean)**   | `pio run -t clean`   | 빌드 부산물(`.pio` 폴더 등)을 삭제합니다.           |
| **장치 찾기**     | `pio device list`    | 현재 컴퓨터와 연결된 보드의 포트 정보를 보여줍니다. |

---

## 7. 🙋‍♂️ 정작가님의 예리한 질문 & 답변 리포트 (Q&A)

### Q1. "보드마다 도구가 다르게 지정된다는 게 무슨 뜻인가요?"

**A**: 칩의 두뇌(CPU 아키텍처)가 다르면 언어가 다릅니다. ESP8266은 Xtensa 언어를, Arduino Uno는 AVR 언어를 씁니다. PlatformIO는 보드 설정만 보고 적절한 번역기(컴파일러)와 배달원(업로더)을 자동으로 가져옵니다.

### Q2. "파일 형식이 .elf와 .bin으로 나뉘는 이유는?"

**A**: **.elf**는 개발자가 분석하기 좋은 정보(함수 이름, 소스 코드 위칠 등)가 가득 담긴 원본입니다. **.bin**은 칩이 먹기 좋게 뼈를 발라낸 순수한 기계어 덩어리(바이너리)입니다. 실제 칩에 구워지는 건 .bin입니다.

### Q3. "Compressed 270640 bytes... 이건 무엇인가요?"

**A**: 업로드 시간을 줄이기 위해 PC에서 데이터를 압축해서 보내는 과정입니다. 칩 내부의 도우미가 이를 실시간으로 풀어서 메모리에 저장합니다. 약 26%의 전송 시간 절약 효과가 있었습니다.

### Q4. "왜 80MHz CPU인데 26MHz 크리스털을 쓰나요? Wi-Fi랑 관련 있나요?"

**A**: 80MHz 크리스털은 비싸고 불안정합니다. 저렴한 26MHz를 받아 내부 PLL 회로로 3배(CPU용) 혹은 90여 배(Wi-Fi용 2.4GHz) 뻥튀기해서 씁니다. 하나의 부품으로 모든 통신 주파수를 만들어내는 것이 이 칩의 최고의 가성비 전략입니다.

### Q5. "D4는 GPIO 2... 이런 숫자는 보드에 적힌 숫자와 같은가요?"

**A**: 보드에 하얗게 인쇄된 글자(D0, D1 등)는 사용자를 위한 별명입니다. 칩 내부의 진짜 주소는 GPIO 번호입니다. 아두이노 프레임워크가 `D4`라고 쓰면 알아서 `GPIO 2`로 매핑해줍니다.

### Q6. "PC처럼 연결된 장치를 보여주는 lspci 같은 유틸은 없나요?"

**A**: 아쉽게도 없습니다. 임베디드 핀은 그냥 구멍(`GPIO`)일 뿐이라 뭐가 꽂혔는지 스스로 인지하지 못합니다. 그래서 우리가 오늘 만든 스캐너처럼 소프트웨어적으로 하나씩 찔러보거나 회로도를 봐야 합니다.

### Q9. "ESP32는 부트 메시지가 아주 친절한데, ESP8266은 왜 이렇게 허술한가요?"

**A**: 세대 차이와 설계 철학의 차이 때문입니다.

1. **자원 제약**: ESP8266은 아주 저렴한 칩을 목표로 설계되어 내부 ROM 용량이 매우 작습니다. 친절한 메시지를 넣을 공간조차 아껴야 했습니다.
2. **부트 로더 구조**: ESP32는 Flash에 담긴 '2단계 부트 로더'가 상세한 정보를 출력하도록 설계된 반면, ESP8266은 칩에 고정된 원시적인 부트 로더가 최소한의 정보만 내뱉고 바로 사용자 코드로 넘어갑니다.
3. **태생의 차이**: ESP8266은 처음에 'Wi-Fi 모뎀'으로 기획되었고, ESP32는 처음부터 '강력한 메인 컨트롤러'를 목표로 만들어졌기 때문입니다.

### Q10. "ESP32는 업로드 속도가 엄청 빠르던데, ESP8266은 왜 느린가요?"

**A**: 주로 USB-to-Serial 컨버터 칩의 품질과 칩의 데이터 처리 능력 차이 때문입니다.

1. **하드웨어 제약**: 많은 ESP8266 보드(NodeMCU 등)는 저가형 통신 칩을 써서 고속(921,600 bps 이상)에서 신호 에러가 잦습니다.
2. **안전 제일**: ESP8266은 고속 업로드 시 실패 확률이 높기 때문에, 우리는 이번 프로젝트에서 가장 안정적인 **115,200 bps**로 속도를 제한해 두었습니다. 반면 ESP32는 하드웨어 설계가 더 탄탄하여 8배 이상 빠른 속도로도 안정적인 업로드가 가능합니다.

---

## 8. 지식의 완성: 용어 및 약어 정리 (Glossary) 📖

오늘 학습한 방대한 분량의 기술 용어들을 다시 한번 정리해 보겠습니다.

| 약어     | 원어 (Full Name)                            | 의미 및 역할                                                        |
| :------- | :------------------------------------------ | :------------------------------------------------------------------ |
| **SoC**  | System on Chip                              | CPU, Wi-Fi, 메모리 등을 칩 하나에 집적한 소형 컴퓨터                |
| **PLL**  | Phase Locked Loop                           | 낮은 기준 주파수를 뻥튀기하여 고주파수(CPU/Wi-Fi)를 만드는 회로     |
| **I2C**  | Inter-Integrated Circuit                    | 2개의 선(SDA, SCL)으로 여러 비트를 전송하는 통신 방식               |
| **SDA**  | Serial Data Line                            | I2C 통신에서 실제 데이터가 오가는 선                                |
| **SCL**  | Serial Clock Line                           | I2C 통신에서 데이터 전송 타이밍을 맞추기 위한 클럭 선               |
| **GPIO** | General Purpose Input/Output                | 소프트웨어로 제어 가능한 범용 입출력 핀                             |
| **UART** | Universal Asynchronous Receiver-Transmitter | 시리얼 통신을 담당하는 하드웨어 (Baud rate 필수)                    |
| **BPS**  | Bits Per Second                             | 1초에 전송되는 비트 수 (통신 속도 단위)                             |
| **API**  | Application Programming Interface           | 개발자가 하드웨어를 쉽게 제어하도록 제공되는 기능 모음              |
| **SDK**  | Software Development Kit                    | 소프트웨어를 개발하기 위한 도구 및 라이브러리 세트                  |
| **IDE**  | Integrated Development Environment          | 코드 작성, 빌드, 디버깅을 한 곳에서 하는 통합 개발 환경             |
| **CLI**  | Command Line Interface                      | 터미널에 명령어를 직접 입력하여 시스템을 제어하는 방식              |
| **RISC** | Reduced Instruction Set Computer            | 작고 빠른 명령어를 사용하는 효율적인 CPU 설계 방식                  |
| **ADC**  | Analog-to-Digital Converter                 | 아날로그 전압 신호를 디지털 숫자로 변환하는 장치                    |
| **ROM**  | Read-Only Memory                            | 한 번 기록하면 지워지지 않는 영구 저장 매체 (부트 로더 등)          |
| **RAM**  | Random Access Memory                        | 프로그램 실행 중에 데이터를 임시로 저장하는 빠른 공간               |
| **ELF**  | Executable and Linkable Format              | 실행 파일 형식이지만, 디버깅 정보가 포함된 원본 파일                |
| **BIN**  | Binary                                      | 칩에 직접 구워지는 순수한 기계어 데이터 파일                        |
| **DMA**  | Direct Memory Access                        | CPU를 거치지 않고 메모리에 직접 데이터를 쓰고 읽는 초고속 전송 기술 |

---

## 9. Day 1 Final Project Code (OLED Dashboard) 💻

오늘 우리가 최종적으로 완성한, 두 페이지로 구성된 시스템 정보 대시보드 코드입니다.

```cpp
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED 설정
#define SCREEN_WIDTH 128 // OLED 너비 (px)
#define SCREEN_HEIGHT 64 // OLED 높이 (px) - 128x64 모델

// 스캐너가 찾은 핀 설정 (중요!)
#define OLED_SDA 14 // D5 (GPIO 14)
#define OLED_SCL 12 // D6 (GPIO 12)

// SSD1306 객체 생성
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(74880); // 부트 로그와 속도 일치

  // I2C 핀 강제 설정
  Wire.begin(OLED_SDA, OLED_SCL);

  // 디스플레이 초기화
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  Serial.println("OLED Layout Updated!");
}

unsigned long lastPageChange = 0;
bool currentPage = 0;

void drawPage1() {
  display.setTextSize(1);
  display.setCursor(25, 4);
  display.println(F("ESP8266 DAY 1"));

  display.setTextSize(2);
  display.setCursor(4, 22);
  display.print(F("Hello Vibe"));

  display.setTextSize(1);
  display.setCursor(4, 42);
  display.println(F("2026.02.07 Seoul, KR"));

  display.setCursor(34, 54);
  display.println(F("Jinho Jung"));
}

void drawPage2() {
  display.setTextSize(1);
  display.setCursor(0, 4);
  display.println(F("SYSTEM INFORMATION"));
  display.drawFastHLine(0, 14, 128, SSD1306_WHITE); // 구분선

  display.setCursor(0, 22);
  display.printf("CPU: %d MHz", ESP.getCpuFreqMHz());

  display.setCursor(0, 34);
  display.printf("RAM: %d Bytes", ESP.getFreeHeap());

  display.setCursor(0, 46);
  display.printf("Chip ID: %06X", ESP.getChipId());

  display.setCursor(0, 56);
  display.printf("Uptime: %lu s", millis()/1000);
}

void loop() {
  unsigned long currentMillis = millis();
  unsigned long duration = (currentPage == 0) ? 3000 : 6000;

  // 페이지별 다른 대기 시간 적용 (P1: 3초, P2: 6초)
  if (currentMillis - lastPageChange > duration) {
    currentPage = !currentPage;
    lastPageChange = currentMillis;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(false);

  if (currentPage == 0) {
    drawPage1();
  } else {
    drawPage2();
  }

  display.display();
  delay(100);
}
```

### Q11. "아이폰으로 찍으면 액정의 일부 라인이 안 보이는 이유는?"

**A**: OLED 디스플레이의 **주사율(Refresh Rate)**과 카메라의 **셔터 스피드**가 일치하지 않기 때문입니다.

1. **눈의 착각**: OLED는 사실 초당 수십 번씩 깜빡이며 화면을 그리지만, 인간의 눈은 잔상 효과로 인해 계속 켜져 있는 것으로 인식합니다.
2. **카메라의 속도**: 스마트폰 카메라는 셔터 스피드가 매우 빠릅니다. OLED가 화면 전체를 채 다 그리기도 전에 사진을 찍어버리기 때문에, 찰나의 순간에 꺼져 있거나 그려지는 중인 부분이 검게(missing lines) 찍히게 됩니다. 이는 하드웨어 고장이 아닌 지극히 정상적인 물리적 현상입니다.

**[해결 방법]**

- **셔터 스피드 조절**: 수동 카메라 앱(ProCam 등)을 써서 셔터 스피드를 1/60초 이하로 낮추면 깨끗하게 찍힙니다.
- **Live Photo**: 라이브 포토로 찍은 뒤 가장 화면이 많이 보이는 프레임을 대표 사진으로 선택하세요.
- **주변 조도 낮추기**: 어두운 곳에서 찍으면 카메라가 자동으로 셔터 스피드를 늦춰 화면이 더 잘 나옵니다.

---

**Review Completed by Antigravity AI.**
_Day 1: Hello World from Vibe Coding!_
