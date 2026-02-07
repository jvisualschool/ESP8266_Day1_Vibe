#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED 설정
#define SCREEN_WIDTH 128 // OLED 너비 (px)
#define SCREEN_HEIGHT 64 // OLED 높이 (px) - 128x64 모델로 수정

// 스캐너가 찾은 핀 설정 (중요!)
#define OLED_SDA 14 // D5 (GPIO 14)
#define OLED_SCL 12 // D6 (GPIO 12)

// SSD1306 객체 생성
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(74880);

  // I2C 핀 강제 설정 (스캐너 결과: SDA=14, SCL=12)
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
  delay(100); // 부드러운 루프를 위해 약간의 대기
}
