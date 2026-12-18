// Mini Project 4: All-in-One Smart Room Safety Monitor (DHT11 + MQ-9 + IR + OLED + Buzzer)
// Default board: ESP32 DevKit (see bottom comments for Arduino UNO changes)

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define OLED_ADDR  0x3C
#define DHT_PIN    4    // ESP32: GPIO 4         | UNO: Pin 7
#define MQ9_PIN    34   // ESP32: GPIO 34 (ADC1) | UNO: A0
#define IR_PIN     14   // ESP32: GPIO 14        | UNO: Pin 4
#define BUZZER_PIN 18   // ESP32: GPIO 18        | UNO: Pin 8

const float TEMP_MAX = 32.0, TEMP_MIN = 15.0;
const int   GAS_LIMIT = 1800; // ESP32 (0-4095) | UNO (0-1023 -> use ~450)

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT11);
unsigned long lastDht = 0;
float tempC = 0, hum = 0;

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  analogReadResolution(12); // ESP32 only! Remove this line for Arduino UNO
  dht.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) while (true);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  // Non-blocking 2s timer for DHT11 so MQ-9 & IR stay fast and responsive
  if (millis() - lastDht >= 2000) {
    float t = dht.readTemperature(), h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) { tempC = t; hum = h; }
    lastDht = millis();
  }

  int gas = analogRead(MQ9_PIN);
  bool ir = (digitalRead(IR_PIN) == LOW);
  bool gasAlert  = (gas >= GAS_LIMIT);
  bool tempAlert = (tempC > TEMP_MAX || (tempC > 0 && tempC < TEMP_MIN));

  String banner = "STATUS: ALL SAFE";
  if      (gasAlert)  banner = "!! GAS LEAK ALERT !!";
  else if (tempAlert) banner = "! TEMP OUT OF RANGE !";
  else if (ir)        banner = "MOTION / ENTRY DETECT";

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);  display.println("SMART SAFETY MONITOR");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setCursor(0, 15); display.printf("Temp: %.1fC Hum: %.0f%%", tempC, hum);
  display.setCursor(0, 28); display.printf("Gas ADC: %4d (%s)", gas, gasAlert ? "HIGH" : "OK");
  display.setCursor(0, 41); display.printf("IR Zone: %s", ir ? "DETECTED" : "CLEAR");
  display.drawLine(0, 51, 127, 51, SSD1306_WHITE);
  display.setCursor(0, 55); display.print(banner);
  display.display();

  // Prioritized Buzzer Alerts: Priority 1 Gas > Priority 2 Temp > Priority 3 IR
  if (gasAlert) {
    tone(BUZZER_PIN, 2500, 120); delay(150);
    tone(BUZZER_PIN, 1800, 120); delay(150);
    noTone(BUZZER_PIN);
  } else if (tempAlert) {
    tone(BUZZER_PIN, 2000, 180); delay(250); noTone(BUZZER_PIN);
  } else if (ir) {
    tone(BUZZER_PIN, 1400, 70);  delay(150); noTone(BUZZER_PIN);
  } else {
    noTone(BUZZER_PIN); delay(200);
  }
}

/* === PROJECT INSTRUCTIONS ===
 * 1. Libraries needed: "Adafruit SSD1306", "Adafruit GFX Library", "DHT sensor library".
 * 2. Combines all 3 sensors onto one OLED dashboard using millis() so DHT11's 2s delay
 *    does NOT freeze Gas or IR detection.
 * 3. Alert Priority: Gas Leak (2-tone siren) > Temp Out of Range (medium beep) > IR Entry (short chirp).
 *
 * === ARDUINO UNO CHANGES ===
 * 1. Pins: DHT_PIN -> 7, MQ9_PIN -> A0, IR_PIN -> 4, BUZZER_PIN -> 8, OLED -> A4(SDA)/A5(SCL).
 * 2. Remove `analogReadResolution(12);` from setup(), and change `GAS_LIMIT` from 1800 to ~450.
 * 3. IMPORTANT — UNO does NOT support display.printf()! Replace the 3 printf lines with:
 *      display.setCursor(0, 15);
 *      display.print("Temp:"); display.print(tempC, 1); display.print("C Hum:"); display.print(hum, 0); display.print("%");
 *      display.setCursor(0, 28);
 *      display.print("Gas ADC:"); display.print(gas); display.print(gasAlert ? " (HIGH)" : " (OK)");
 *      display.setCursor(0, 41);
 *      display.print("IR Zone:"); display.print(ir ? "DETECTED" : "CLEAR");
 * 4. Note: On UNO (2KB RAM), if SSD1306 + String uses too much RAM, shorten text or use F("...").
 *
 * === PIN INSTRUCTIONS (UNO & ESP32) ===
 * MQ-9 / MQ-2 (VCC, GND, AO)     -> ESP32: VIN(5V), GND, 10k/20k->34 | UNO: 5V, GND, A0
 * DHT11 (VCC, GND, DOUT)         -> ESP32: 3V3, GND, GPIO 4           | UNO: 5V, GND, Pin 7
 * IR Obstacle (VCC, GND, OUT)    -> ESP32: 3V3, GND, GPIO 14          | UNO: 5V, GND, Pin 4
 * 0.96" OLED (VDD, GND, SDA, SCL)-> ESP32: 3V3, GND, 21, 22           | UNO: 5V, GND, A4, A5
 * Piezo Buzzer (+ Long, - Short) -> ESP32: GPIO 18, GND               | UNO: Pin 8, GND
 */
