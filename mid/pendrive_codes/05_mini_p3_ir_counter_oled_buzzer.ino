// Mini Project 3: IR Proximity Counter & Limit Alert (IR + 0.96" OLED + Buzzer)
// Default board: ESP32 DevKit (see bottom comments for Arduino UNO changes)

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_ADDR  0x3C
#define IR_PIN     14   // ESP32: GPIO 14 | UNO: Pin 4
#define BUZZER_PIN 18   // ESP32: GPIO 18 | UNO: Pin 8

const int MAX_LIMIT = 10;
int count = 0;
bool prevDetect = false;

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) while (true);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  bool detected = (digitalRead(IR_PIN) == LOW); // Active-LOW: LOW = obstacle present

  if (detected && !prevDetect) { // Count only once per passing object (edge detection)
    count++;
    if (count >= MAX_LIMIT) {
      for (int i = 0; i < 3; i++) { tone(BUZZER_PIN, 2500, 150); delay(200); }
    } else {
      tone(BUZZER_PIN, 1500, 90); delay(100);
    }
    noTone(BUZZER_PIN);
  }
  prevDetect = detected;

  display.clearDisplay();
  display.setTextSize(1); display.setCursor(0, 0);
  display.println("IR PROXIMITY COUNTER");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setTextSize(2); display.setCursor(0, 18);
  display.printf("CNT:%d/%d", count, MAX_LIMIT);
  display.setTextSize(1);
  display.setCursor(0, 42); display.print(detected ? "STATE: DETECTED" : "STATE: CLEAR");
  display.setCursor(0, 54); display.print(count >= MAX_LIMIT ? "ALERT: LIMIT REACHED!" : "STATUS: MONITORING");
  display.display();
  delay(80);
}

/* === PROJECT INSTRUCTIONS ===
 * 1. Libraries needed: "Adafruit SSD1306", "Adafruit GFX Library".
 * 2. Counts objects passing the IR sensor (Active-LOW), beeps once per object,
 *    and triggers a triple beep when count >= 10.
 * 3. Uses `prevDetect` edge-detection so holding a hand in front only counts +1 (not +100).
 *
 * === ARDUINO UNO CHANGES ===
 * 1. Pins: Change IR_PIN to 4, BUZZER_PIN to 8 (OLED uses A4=SDA, A5=SCL).
 * 2. IMPORTANT — UNO does NOT support display.printf()! Replace that line with:
 *      display.print("CNT:"); display.print(count); display.print("/"); display.print(MAX_LIMIT);
 *
 * === PIN INSTRUCTIONS (UNO & ESP32) ===
 * IR Obstacle (VCC, GND, OUT)     -> ESP32: 3V3, GND, GPIO 14 | UNO: 5V, GND, Pin 4
 * 0.96" OLED (VDD, GND, SDA, SCL) -> ESP32: 3V3, GND, 21, 22  | UNO: 5V, GND, A4, A5
 * Piezo Buzzer (+ Long, - Short)  -> ESP32: GPIO 18, GND      | UNO: Pin 8, GND
 */
