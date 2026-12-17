// Module 2: Push Button (INPUT_PULLUP) controlling LED & Buzzer
// Uncomment the block for the board you are using:

// --- Arduino UNO Pins ---
const int btnPin = 2;
const int ledPin = 9;
const int buzPin = 8;

// --- ESP32 Pins ---
// const int btnPin = 19;
// const int ledPin = 23;
// const int buzPin = 27;

void setup() {
  Serial.begin(9600);
  pinMode(btnPin, INPUT_PULLUP); // HIGH = unpressed, LOW = pressed
  pinMode(ledPin, OUTPUT);
  pinMode(buzPin, OUTPUT);
}

void loop() {
  int btnState = digitalRead(btnPin);
  Serial.println(btnState);

  if (btnState == LOW) { // Button PRESSED
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzPin, HIGH); // For passive buzzer, use: tone(buzPin, 1000);
  } else {               // Button RELEASED
    digitalWrite(ledPin, LOW);
    digitalWrite(buzPin, LOW);  // For passive buzzer, use: noTone(buzPin);
  }

  delay(50);
}

/* === PIN INSTRUCTIONS (UNO & ESP32) ===
 * Push Button Leg 1 ------------------------------> UNO: Pin 2   | ESP32: GPIO 19 (D19)
 * Push Button Diagonal Leg 2 ---------------------> UNO: GND     | ESP32: GND
 * LED Long Leg (+) --> 220 ohm Resistor ----------> UNO: Pin 9~  | ESP32: GPIO 23 (D23)
 * LED Short Leg (-) ------------------------------> UNO: GND     | ESP32: GND
 * Buzzer Long Leg (+) ----------------------------> UNO: Pin 8   | ESP32: GPIO 27 (D27)
 * Buzzer Short Leg (-) ---------------------------> UNO: GND     | ESP32: GND
 */
