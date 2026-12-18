// Sonar (HC-SR04) Distance Measurement on 0.96" I2C OLED & Serial Monitor
// Default board: Arduino UNO (see bottom comments for ESP32 changes)

#include <Adafruit_GFX.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>

#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(128, 64, &Wire, OLED_RESET);

int trigpin = 5;   // UNO: Pin 5 | ESP32: GPIO 5
int echopin = 6;   // UNO: Pin 6 | ESP32: GPIO 18 (change to 18 for ESP32)

void setup() {
  pinMode(trigpin, OUTPUT);
  pinMode(echopin, INPUT);
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.display();
}

void loop() {
  digitalWrite(trigpin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigpin, LOW);

  long dur = pulseIn(echopin, HIGH);
  float dist = (dur * 0.034) / 2.0;

  Serial.print("distance: ");
  Serial.print(dist);
  Serial.println();

  display.clearDisplay();
  display.setCursor(0, 12);
  display.print("distance --> ");
  display.println(dist);
  display.display();

  delay(1000);
}

/* === PROJECT INSTRUCTIONS ===
 * 1. Libraries needed: "Adafruit SSD1306", "Adafruit GFX Library".
 * 2. Sends a 10 us pulse on Trig, measures round-trip Echo time with pulseIn(),
 *    and converts to cm using (duration * 0.034) / 2.0.
 * 3. Prints distance to both Serial Monitor (9600 baud) and 0.96" I2C OLED.
 *
 * === ESP32 CHANGES ===
 * 1. Change `int echopin = 6;` to `int echopin = 18;` (keep `trigpin = 5;`).
 * 2. Power HC-SR04 VCC from `VIN` (5V from USB), and OLED VDD from `3V3`.
 * 3. Optional 3.3V safety: Use a 1kΩ / 2kΩ voltage divider on Echo -> GPIO 18.
 *
 * === PIN INSTRUCTIONS (UNO & ESP32) ===
 * HC-SR04 (VCC, GND, Trig, Echo) -> UNO: 5V, GND, Pin 5, Pin 6
 *                                -> ESP32: VIN (5V), GND, GPIO 5, GPIO 18
 * 0.96" OLED (VDD, GND, SDA, SCL)-> UNO: 5V, GND, A4, A5
 *                                -> ESP32: 3V3, GND, GPIO 21, GPIO 22
 */
