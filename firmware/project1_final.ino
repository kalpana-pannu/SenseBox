/*
  Project 1: Air Alert Station (SenseBox) - FINAL REAL-HARDWARE VERSION
  Board: ESP32 Dev Module

  Wiring:
    OLED     SDA GPIO21, SCL GPIO22, VCC 3V3, GND
    DHT22    DATA GPIO4, VCC 3V3, GND (4-pin sensor needs 10k pull-up VCC-DATA)
    MQ135    AOUT -> GPIO34 (through 10k/10k divider if VCC is 5V),
             VCC 5V (or 3V3 with no divider), GND
    Buzzer   3-pin module: I/O GPIO18, VCC 3V3, GND
    LEDs     Green GPIO25, Yellow GPIO26, Red GPIO27 (each through 220 ohm to GND)

  Libraries: DHT sensor library (Adafruit), Adafruit Unified Sensor,
             Adafruit SSD1306, Adafruit GFX Library
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ---------- PINS ----------
#define DHT_PIN      4
#define MQ_PIN       34
#define BUZZER_PIN   18
#define LED_GREEN    25
#define LED_YELLOW   26
#define LED_RED      27
#define OLED_SDA     21
#define OLED_SCL     22

// 3-pin buzzer modules are usually active-LOW (beep when pin is LOW).
// If it beeps when it should be silent, change this to false.
#define BUZZER_ACTIVE_LOW true

// ---------- THRESHOLDS (change above clean-air baseline) ----------
// Tuned from logged data (MQ135 at 5V through a 10k/10k divider).
// Clean-air wobble is about +/-7; perfume test gave deltas above 100.
const int YELLOW_ON  = 15;
const int YELLOW_OFF = 9;
const int RED_ON     = 30;
const int RED_OFF    = 20;

// ---------- TIMING ----------
const unsigned long SAMPLE_MS = 2000;    // DHT22 needs >= 2 s between reads
const unsigned long SCREEN_MS = 3000;    // switch OLED screen every 3 s
const unsigned long CAL_MS    = 30000;   // baseline calibration at boot

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT22);

enum AirState { GREEN, YELLOW, RED };
AirState state = GREEN;

float temperature = 0, humidity = 0;
int mqValue = 0, baseline = 0, delta = 0;
unsigned long lastSample = 0, lastScreen = 0;
int screenIndex = 0;

// Average 10 quick readings to reduce noise
int readMQ() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(MQ_PIN);
    delay(5);
  }
  return sum / 10;
}

void buzzer(bool on) {
  digitalWrite(BUZZER_PIN, (on != BUZZER_ACTIVE_LOW) ? HIGH : LOW);
}

void setLeds(AirState s) {
  digitalWrite(LED_GREEN,  s == GREEN);
  digitalWrite(LED_YELLOW, s == YELLOW);
  digitalWrite(LED_RED,    s == RED);
}

// State machine with hysteresis (turn on high, turn off lower)
void updateState() {
  switch (state) {
    case GREEN:
      if (delta >= YELLOW_ON) state = YELLOW;
      break;
    case YELLOW:
      if (delta >= RED_ON) state = RED;
      else if (delta < YELLOW_OFF) state = GREEN;
      break;
    case RED:
      if (delta < RED_OFF) state = YELLOW;
      break;
  }
}

const char* stateName(AirState s) {
  return s == GREEN ? "GOOD" : (s == YELLOW ? "WARNING" : "BAD AIR");
}

void drawScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  if (screenIndex == 0) {
    display.println("AIR");
    display.setTextSize(2);
    display.setCursor(0, 16);
    display.println(stateName(state));
    display.setTextSize(1);
    display.setCursor(0, 44);
    display.print("Change: ");
    display.println(delta);
  } else {
    display.println("CLIMATE");
    display.setTextSize(2);
    display.setCursor(0, 16);
    display.print(temperature, 1);
    display.println(" C");
    display.print(humidity, 0);
    display.println(" %RH");
  }
  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  buzzer(false);

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found - check wiring");
    while (true) delay(1000);
  }
  dht.begin();
  analogReadResolution(12);

  // Calibration: measure clean air to set the baseline
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Calibrating...");
  display.println("Keep air clean");
  display.display();

  unsigned long start = millis();
  long sum = 0; int n = 0;
  while (millis() - start < CAL_MS) {
    sum += readMQ(); n++;
    delay(200);
  }
  baseline = sum / n;
  Serial.print("Baseline: "); Serial.println(baseline);
  Serial.println("ms,temp_C,humidity,mq_raw,mq_delta,state");
}

void loop() {
  unsigned long now = millis();

  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) { temperature = t; humidity = h; }

    mqValue = readMQ();
    delta = mqValue - baseline;
    updateState();
    setLeds(state);

    // CSV line for your log
    Serial.print(now); Serial.print(",");
    Serial.print(temperature, 1); Serial.print(",");
    Serial.print(humidity, 0); Serial.print(",");
    Serial.print(mqValue); Serial.print(",");
    Serial.print(delta); Serial.print(",");
    Serial.println(stateName(state));
  }

  if (now - lastScreen >= SCREEN_MS) {
    lastScreen = now;
    screenIndex = (screenIndex + 1) % 2;
  }
  drawScreen();

  // Beep only in RED (500 ms on / 500 ms off)
  buzzer(state == RED && ((now / 500) % 2 == 0));
}
