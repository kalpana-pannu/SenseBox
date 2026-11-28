/*
  Project 1: Air Alert Station - WOKWI + 2-PIN BUZZER VERSION
  Wokwi: a potentiometer on GPIO34 stands in for the MQ135.
  Real build: connect the MQ135 (through the 10k/18k divider) to GPIO34
  and raise CAL_MS to 30000.

  Wokwi libraries.txt (paste into the "libraries.txt" tab):
    DHT sensor library
    Adafruit Unified Sensor
    Adafruit SSD1306
    Adafruit GFX Library
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ---------- PINS ----------
#define DHT_PIN      4
#define MQ_PIN       34   // pot middle pin in Wokwi / MQ135 via divider in real life
#define BUZZER_PIN   18   // buzzer + (pin 1 in Wokwi), other pin to GND
#define LED_GREEN    25
#define LED_YELLOW   26
#define LED_RED      27
#define OLED_SDA     21
#define OLED_SCL     22

// true  = passive buzzer or Wokwi buzzer (tone)
// false = active buzzer (plain HIGH/LOW)
#define USE_TONE true

// ---------- THRESHOLDS (change above baseline) ----------
const int YELLOW_ON  = 150;
const int YELLOW_OFF = 100;
const int RED_ON     = 350;
const int RED_OFF    = 250;

// ---------- TIMING ----------
const unsigned long SAMPLE_MS = 2000;
const unsigned long SCREEN_MS = 3000;
const unsigned long CAL_MS    = 5000;   // 5 s in Wokwi, use 30000 on real hardware

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT22);

enum AirState { GREEN, YELLOW, RED };
AirState state = GREEN;

float temperature = 0, humidity = 0;
int mqValue = 0, baseline = 0, delta = 0;
unsigned long lastSample = 0, lastScreen = 0;
int screenIndex = 0;

int readMQ() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(MQ_PIN);
    delay(5);
  }
  return sum / 10;
}

void buzzer(bool on) {
  if (USE_TONE) {
    if (on) tone(BUZZER_PIN, 2000);
    else    noTone(BUZZER_PIN);
  } else {
    digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
  }
}

void setLeds(AirState s) {
  digitalWrite(LED_GREEN,  s == GREEN);
  digitalWrite(LED_YELLOW, s == YELLOW);
  digitalWrite(LED_RED,    s == RED);
}

// State machine with hysteresis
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
  if (!USE_TONE) pinMode(BUZZER_PIN, OUTPUT);
  buzzer(false);

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found - check wiring");
    while (true) delay(1000);
  }
  dht.begin();
  analogReadResolution(12);

  // Calibration: in Wokwi, keep the potentiometer at its LOW position now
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
