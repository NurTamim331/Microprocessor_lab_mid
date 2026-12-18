// Mini Project 1: Temperature & Humidity Alert (DHT11 + 0.96" OLED + Buzzer)
// Default board: ESP32 DevKit (see bottom comments for Arduino UNO changes)

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define OLED_ADDR  0x3C
#define DHT_PIN    4    // ESP32: GPIO 4  | UNO: Pin 7
#define BUZZER_PIN 18   // ESP32: GPIO 18 | UNO: Pin 8

const float TEMP_HIGH = 32.0, TEMP_LOW = 15.0;
const float HUM_HIGH  = 80.0, HUM_LOW  = 30.0;

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT11);

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  dht.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) while (true);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) { delay(2000); return; }

  String status = "STATUS: NORMAL";
  bool alert = false;
  if      (t > TEMP_HIGH) { status = "ALERT: HIGH TEMP!"; alert = true; }
  else if (t < TEMP_LOW)  { status = "ALERT: LOW TEMP!";  alert = true; }
  else if (h > HUM_HIGH)  { status = "ALERT: HIGH HUM!";  alert = true; }
  else if (h < HUM_LOW)   { status = "ALERT: LOW HUM!";   alert = true; }

  display.clearDisplay();
  display.setTextSize(1); display.setCursor(0, 0);
  display.println("DHT11 ENV MONITOR");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 16); display.printf("T:%.1fC", t);
  display.setCursor(0, 36); display.printf("H:%.0f%%", h);
  display.setTextSize(1); display.setCursor(0, 55);
  display.print(status);
  display.display();

  if (alert) {
    tone(BUZZER_PIN, 2000, 250); delay(350);
    tone(BUZZER_PIN, 2000, 250); delay(350);
    noTone(BUZZER_PIN);
  }
  delay(2000);
}

/* === PROJECT INSTRUCTIONS ===
 * 1. Libraries needed: "Adafruit SSD1306", "Adafruit GFX Library", "DHT sensor library".
 * 2. Displays live Temp & Humidity on OLED. Beeps twice if Temp > 32C / < 15C or Hum > 80% / < 30%.
 * 3. Testing in Wokwi? Change DHT11 to DHT22 in `DHT dht(DHT_PIN, DHT22);`.
 *
 * === ARDUINO UNO CHANGES ===
 * 1. Pins: Change DHT_PIN to 7, BUZZER_PIN to 8 (OLED uses A4=SDA, A5=SCL automatically).
 * 2. Serial: Change Serial.begin(115200) to Serial.begin(9600) (or set Monitor to 115200).
 * 3. IMPORTANT — UNO does NOT support display.printf()! Replace those 2 lines with:
 *      display.setCursor(0, 16); display.print("T:"); display.print(t, 1); display.print("C");
 *      display.setCursor(0, 36); display.print("H:"); display.print(h, 0); display.print("%");
 *
 * === PIN INSTRUCTIONS (UNO & ESP32) ===
 * DHT11 (VCC, DOUT, GND) -------> ESP32: 3V3, GPIO 4, GND      | UNO: 5V, Pin 7, GND
 * 0.96" OLED (VDD, GND, SDA, SCL) -> ESP32: 3V3, GND, 21, 22    | UNO: 5V, GND, A4, A5
 * Piezo Buzzer (+ Long, - Short)  -> ESP32: GPIO 18, GND        | UNO: Pin 8, GND
 */
