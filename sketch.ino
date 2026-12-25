#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int POT_PINS[3] = {34, 35, 32};
const int RED_LED     = 26;
const int GREEN_LED   = 27;
const int BUZZER      = 25;

const int LIMIT = 70;   // alarm when any reading goes above this (%)

Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool alarmOn = false;

void setup() {
  Serial.begin(115200);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Wire.begin(21, 22);   // SDA, SCL
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (true) delay(100);
  }
  display.setTextColor(SSD1306_WHITE);
  digitalWrite(GREEN_LED, HIGH);
}

void loop() {
  int value[3];
  bool high = false;

  for (int i = 0; i < 3; i++) {
    value[i] = map(analogRead(POT_PINS[i]), 0, 4095, 0, 100);
    if (value[i] > LIMIT) high = true;
  }

  // change outputs only when the state changes
  if (high != alarmOn) {
    alarmOn = high;
    digitalWrite(RED_LED, alarmOn ? HIGH : LOW);
    digitalWrite(GREEN_LED, alarmOn ? LOW : HIGH);
    if (alarmOn) tone(BUZZER, 1000);
    else noTone(BUZZER);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SENSOR MONITOR");

  for (int i = 0; i < 3; i++) {
    display.setCursor(0, 16 + i * 11);
    display.print("Sensor ");
    display.print(i + 1);
    display.print(": ");
    display.print(value[i]);
    display.print("%");
    if (value[i] > LIMIT) display.print(" HIGH");
  }

  display.setCursor(0, 54);
  display.print(alarmOn ? "Status: ALERT!" : "Status: NORMAL");
  display.display();

  delay(100);
}
