// Module 4: MQ-2 Gas Sensor (Raw ADC + PPM Formula + LED & Buzzer Alert)
// Uncomment the block for the board you are using:

// --- Arduino UNO Settings (10-bit ADC, 5V logic) ---
const int mq2Pin = A0;
const int ledPin = 9;
const int buzPin = 8;
const float VREF = 5.0;
const float ADC_MAX = 1023.0;

// --- ESP32 Settings (12-bit ADC1, 3.3V logic) ---
// const int mq2Pin = 34;       // Use 10k/20k voltage divider if MQ-2 VCC is 5V
// const int ledPin = 23;
// const int buzPin = 27;
// const float VREF = 3.3;
// const float ADC_MAX = 4095.0;

// Class MQ-2 PPM Constants (Smoke calibration from Week 2 lab)
#define RL 10.0     // Load resistance (10 kOhm)
#define Ro 20.0     // Resistance in fresh air (20 kOhm)
#define m -0.263    // Slope from datasheet log-log graph
#define b 0.42      // Intercept from datasheet log-log graph

const float GAS_LIMIT_PPM = 300.0; // Alarm threshold in PPM

void setup() {
  Serial.begin(9600); // Use 115200 if preferred on ESP32
  pinMode(ledPin, OUTPUT);
  pinMode(buzPin, OUTPUT);
  Serial.println("MQ-2 warming up...");
  delay(2000); // Class code uses 20000 (20 sec) for full heater warm-up
}

void loop() {
  float sensorValue = analogRead(mq2Pin);
  float VRL = sensorValue * (VREF / ADC_MAX); // Convert ADC to Voltage

  float ppm = 0.0;
  if (VRL > 0.01) { // Avoid division by zero
    float Rs = ((5.0 * RL) / VRL) - RL;       // Sensor resistance (5V heater supply)
    float ratio = Rs / Ro;                    // Fresh-air ratio
    ppm = pow(10, ((log10(ratio) - b) / m));  // Log-log line to PPM
  }

  Serial.print("Raw ADC: ");
  Serial.print(sensorValue);
  Serial.print(" | PPM: ");
  Serial.println(ppm);

  // Gas Detection Decision: Trigger LED & Buzzer if PPM exceeds limit
  if (ppm > GAS_LIMIT_PPM) {
    Serial.println("ALERT: Gas / Smoke Detected!");
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzPin, HIGH);
    //tone(buzpin,1000); in the simulator, tone worked only
  } else {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzPin, LOW);
    // notone(buzpin) ; in the simulator, notone was used to silent the buzzer
  }

  delay(500);
}

/* === PIN INSTRUCTIONS (UNO & ESP32) ===
 * MQ-2 VCC ---------------------------------------> UNO: 5V      | ESP32: VIN (5V)
 * MQ-2 GND ---------------------------------------> UNO: GND     | ESP32: GND
 * MQ-2 A0 (Analog Out) ---------------------------> UNO: A0      | ESP32: GPIO 34 (D34) [ADC1; use 10k/20k divider]
 * LED Long Leg (+) --> 220 ohm Resistor ----------> UNO: Pin 9~  | ESP32: GPIO 23 (D23)
 * LED Short Leg (-) ------------------------------> UNO: GND     | ESP32: GND
 * Buzzer Long Leg (+) ----------------------------> UNO: Pin 8   | ESP32: GPIO 27 (D27)
 * Buzzer Short Leg (-) ---------------------------> UNO: GND     | ESP32: GND
 */
