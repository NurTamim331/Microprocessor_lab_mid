int trigpin = 5;
int echopin = 6;
int buzzerpin = 8;
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(128, 64, &Wire, -1);
void setup() {
  pinMode(trigpin, OUTPUT);
  pinMode(echopin, INPUT);
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR))
    while (true)
      ;
  display.setTextColor(SSD1306_WHITE);
}
void loop() {
  digitalWrite(trigpin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigpin, LOW);
  long duration = pulseInLong(echopin, HIGH);
  long dist = (duration * 0.034) / 2.0;
  Serial.print("Distance --> ");
  Serial.print(dist);
  Serial.println("  cm");
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Distance");
  display.println(dist);
   
  display.display();
  delay(80);
  if (dist < 10) {
    tone(buzzerpin, 1000);
  } else {
    noTone(buzzerpin);
  }
  delay(1000);
}
