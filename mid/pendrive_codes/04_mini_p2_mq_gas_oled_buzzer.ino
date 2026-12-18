// Mini Project 2: Gas Leak Detector (MQ-9 / MQ-2 + 0.96" OLED + Buzzer)
// Default board: ESP32 DevKit (see bottom comments for Arduino UNO changes)

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_ADDR  0x3C
#define MQ9_PIN    34   // ESP32: GPIO 34 (ADC1) | UNO: A0
#define BUZZER_PIN 18   // ESP32: GPIO 18        | UNO: Pin 8

const int GAS_LIMIT = 1800; // ESP32 12-bit (0-4095) | UNO 10-bit (0-1023 -> use ~450)

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  analogReadResolution(12); // ESP32 only! Remove this line for Arduino UNO
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) while (true);
  display.setTextColor(SSD1306_WHITE);

  // 20-second heater warm-up
  for (int i = 20; i > 0; i--) {
    display.clearDisplay();
    display.setTextSize(1); display.setCursor(10, 24);
    display.printf("MQ-9 Warming: %ds", i);
    display.display();
    delay(1000);
  }
}

void loop() {
  int gas = analogRead(MQ9_PIN);
  int bar = map(constrain(gas, 0, 4095), 0, 4095, 0, 120);
  bool danger = (gas >= GAS_LIMIT);

  display.clearDisplay();
  display.setTextSize(1); display.setCursor(0, 0);
  display.println("MQ-9 GAS DETECTOR");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setTextSize(2); display.setCursor(0, 16);
  display.printf("ADC:%d", gas);
  display.drawRect(0, 38, 124, 10, SSD1306_WHITE);
  display.fillRect(2, 40, bar, 6, SSD1306_WHITE);
  display.setTextSize(1); display.setCursor(0, 54);
  display.print(danger ? "DANGER! GAS LEAK!" : "STATUS: AIR SAFE");
  display.display();

  if (danger) {
    tone(BUZZER_PIN, 2400, 150); delay(180);
    tone(BUZZER_PIN, 1800, 150); delay(180);
    noTone(BUZZER_PIN);
  } else {
    noTone(BUZZER_PIN); delay(300);
  }
}

/* === PROJECT INSTRUCTIONS ===
 * 1. Libraries needed: "Adafruit SSD1306", "Adafruit GFX Library".
 * 2. Waits 20s for MQ-9/MQ-2 heater warm-up, then draws live ADC value + bar graph on OLED.
 * 3. If gas >= GAS_LIMIT, shows "DANGER! GAS LEAK!" and sounds a two-tone siren.
 * 4. ESP32 3.3V Safety: Power MQ sensor from VIN (5V), and use a 10k/20k voltage divider
 *    on AO -> GPIO 34 so the signal never exceeds 3.3V!
 *
 * === ARDUINO UNO CHANGES ===
 * 1. Pins: Change MQ9_PIN to A0, BUZZER_PIN to 8 (OLED uses A4=SDA, A5=SCL).
 *    No voltage divider needed on UNO (UNO is 5V logic).
 * 2. Remove `analogReadResolution(12);` from setup() (UNO is fixed 10-bit: 0-1023).
 * 3. Change `4095` to `1023` in map()/constrain(), and change `GAS_LIMIT` from 1800 to ~450.
 * 4. IMPORTANT — UNO does NOT support display.printf()! Replace them with display.print():
 *      Warm-up: display.print("MQ-9 Warming: "); display.print(i); display.print("s");
 *      Loop:    display.print("ADC:"); display.print(gas);
 *
 * === PIN INSTRUCTIONS (UNO & ESP32) ===
 * MQ-9 / MQ-2 (VCC, GND, AO) -----> ESP32: VIN(5V), GND, 10k/20k->34 | UNO: 5V, GND, A0
 * 0.96" OLED (VDD, GND, SDA, SCL) -> ESP32: 3V3, GND, 21, 22          | UNO: 5V, GND, A4, A5
 * Piezo Buzzer (+ Long, - Short)  -> ESP32: GPIO 18, GND              | UNO: Pin 8, GND
 */
