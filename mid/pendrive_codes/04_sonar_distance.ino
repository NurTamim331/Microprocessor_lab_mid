// Module 3: Ultrasonic Sonar (HC-SR04) Distance + Proximity Alert
// Uncomment the block for the board you are using:

// --- Arduino UNO Pins ---
const int trigPin = 5;
const int echoPin = 6;
const int ledPin  = 9;
const int buzPin  = 8;

// --- ESP32 Pins ---
// const int trigPin = 5;
// const int echoPin = 18;
// const int ledPin  = 23;
// const int buzPin  = 27;

const float ALERT_CM = 15.0; // Trigger alert if object is closer than 15 cm

void setup() {
  Serial.begin(9600); // Use 115200 if preferred on ESP32
  pinMode(trigPin, OUTPUT); // Board sends 10 us pulse
  pinMode(echoPin, INPUT);  // Board listens for echo pulse
  pinMode(ledPin, OUTPUT);
  pinMode(buzPin, OUTPUT);
}

void loop() {
  // 1. Send a clean 10 us trigger pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 2. Measure round-trip echo time in microseconds (30000 us timeout)
  long duration = pulseIn(echoPin, HIGH, 30000);

  // 3. Convert to distance in cm: (duration * 0.034) / 2
  float distanceCm = (duration * 0.034) / 2.0;

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  // 4. Proximity Alert (ignore 0 which means out-of-range timeout)
  if (distanceCm > 0 && distanceCm < ALERT_CM) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzPin, LOW);
  }

  delay(200);
}

/* === PIN INSTRUCTIONS (UNO & ESP32) ===
 * HC-SR04 VCC ------------------------------------> UNO: 5V      | ESP32: VIN (5V)
 * HC-SR04 GND ------------------------------------> UNO: GND     | ESP32: GND
 * HC-SR04 Trig -----------------------------------> UNO: Pin 5   | ESP32: GPIO 5 (D5)
 * HC-SR04 Echo -----------------------------------> UNO: Pin 6   | ESP32: GPIO 18 (D18) [use 1k/2k divider on ESP32 if available]
 * LED Long Leg (+) --> 220 ohm Resistor ----------> UNO: Pin 9~  | ESP32: GPIO 23 (D23)
 * LED Short Leg (-) ------------------------------> UNO: GND     | ESP32: GND
 * Buzzer Long Leg (+) ----------------------------> UNO: Pin 8   | ESP32: GPIO 27 (D27)
 * Buzzer Short Leg (-) ---------------------------> UNO: GND     | ESP32: GND
 */
