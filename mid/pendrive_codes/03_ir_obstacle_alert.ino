// Module 3: IR Obstacle Sensor (Active-LOW) with LED & Buzzer Alert
// Uncomment the block for the board you are using:

// --- Arduino UNO Pins ---
const int irPin  = 4;
const int ledPin = 9;
const int buzPin = 8;

// --- ESP32 Pins ---
// const int irPin  = 14;
// const int ledPin = 23;
// const int buzPin = 27;

void setup() {
  Serial.begin(9600); // Use 115200 if preferred on ESP32
  pinMode(irPin, INPUT);   // Active-LOW: LOW = obstacle, HIGH = clear
  pinMode(ledPin, OUTPUT);
  pinMode(buzPin, OUTPUT);
}

void loop() {
  int irState = digitalRead(irPin);

  if (irState == LOW) { // Obstacle DETECTED
    Serial.println("Obstacle Detected!");
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzPin, HIGH); // For passive buzzer: tone(buzPin, 1000);
  } else {              // Path CLEAR
    Serial.println("Clear");
    digitalWrite(ledPin, LOW);
    digitalWrite(buzPin, LOW);  // For passive buzzer: noTone(buzPin);
  }

  delay(150);
}

/* === PIN INSTRUCTIONS (UNO & ESP32) ===
 * IR Sensor VCC ----------------------------------> UNO: 5V      | ESP32: 3V3
 * IR Sensor GND ----------------------------------> UNO: GND     | ESP32: GND
 * IR Sensor OUT ----------------------------------> UNO: Pin 4   | ESP32: GPIO 14 (D14)
 * LED Long Leg (+) --> 220 ohm Resistor ----------> UNO: Pin 9~  | ESP32: GPIO 23 (D23)
 * LED Short Leg (-) ------------------------------> UNO: GND     | ESP32: GND
 * Buzzer Long Leg (+) ----------------------------> UNO: Pin 8   | ESP32: GPIO 27 (D27)
 * Buzzer Short Leg (-) ---------------------------> UNO: GND     | ESP32: GND
 */
