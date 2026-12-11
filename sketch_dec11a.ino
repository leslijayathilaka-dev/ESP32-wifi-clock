
#include <WiFi.h>
#include <Wire.h>
#include <time.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// Wi-Fi details
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Sri Lanka UTC +5:30
const long GMT_OFFSET = 19800;
const int DAYLIGHT_OFFSET = 0;

unsigned long lastWiFiAttempt = 0;

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println("Connecting to WiFi...");
  display.display();

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 15000) {
    delay(300);
  }

  if (WiFi.status() == WL_CONNECTED) {
    configTime(
      GMT_OFFSET,
      DAYLIGHT_OFFSET,
      "pool.ntp.org",
      "time.google.com"
    );
  }

  lastWiFiAttempt = millis();
}

void drawClock() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Top status line
  display.setTextSize(1);
  display.setCursor(2, 2);

  if (WiFi.status() == WL_CONNECTED) {
    display.print("WIFI CONNECTED");
  } else {
    display.print("WIFI DISCONNECTED");
  }

  display.drawLine(0, 13, 127, 13, SSD1306_WHITE);

  struct tm timeInfo;

  if (!getLocalTime(&timeInfo, 100)) {
    display.setTextSize(1);
    display.setCursor(15, 30);
    display.println("Waiting for time...");
    display.display();
    return;
  }

  char timeText[6];
  char secondsText[3];
  char dateText[20];
  char dayText[12];

  strftime(timeText, sizeof(timeText),
           "%H:%M", &timeInfo);

  strftime(secondsText, sizeof(secondsText),
           "%S", &timeInfo);

  strftime(dateText, sizeof(dateText),
           "%d %b %Y", &timeInfo);

  strftime(dayText, sizeof(dayText),
           "%A", &timeInfo);

  // Large time
  display.setTextSize(3);
  display.setCursor(3, 21);
  display.print(timeText);

  // Seconds
  display.setTextSize(1);
  display.setCursor(101, 36);
  display.print(secondsText);

  // Day
  display.setCursor(3, 49);
  display.print(dayText);

  // Date
  display.setCursor(3, 57);
  display.print(dateText);

  display.display();
}

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS)) {
    Serial.println("OLED not found!");
    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.display();

  connectWiFi();
}

void loop() {
  // Reconnect if Wi-Fi is disconnected
  if (WiFi.status() != WL_CONNECTED &&
      millis() - lastWiFiAttempt > 15000) {
    connectWiFi();
  }

  drawClock();

  delay(250);
}
