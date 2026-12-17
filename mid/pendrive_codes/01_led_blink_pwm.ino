// Module 2: LED Blink & PWM Fade (Arduino UNO & ESP32)
// Uncomment the line for the board you are using:

const int ledPin = 9;    // Arduino UNO (PWM pin 9~)
// const int ledPin = 23; // ESP32 (GPIO 23)

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // 1. Digital Blink (ON / OFF)
  digitalWrite(ledPin, HIGH);
  delay(500);
  digitalWrite(ledPin, LOW);
  delay(500);

  // 2. PWM Fade Up & Down (0 to 255)
  for (int brightness = 0; brightness <= 255; brightness += 5) {
    analogWrite(ledPin, brightness);
    delay(20);
  }
  for (int brightness = 255; brightness >= 0; brightness -= 5) {
    analogWrite(ledPin, brightness);
    delay(20);
  }
}

/* === PIN INSTRUCTIONS (UNO & ESP32) ===
 * LED Long Leg (+, Anode)  --> 220 ohm Resistor --> UNO: Pin 9~  | ESP32: GPIO 23 (D23)
 * LED Short Leg (-, Cathode) --------------------> UNO: GND     | ESP32: GND
 */
