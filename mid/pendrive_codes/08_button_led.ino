// Push Button (INPUT_PULLUP) controlling an LED (Standalone, no Buzzer)
// Default board: Arduino UNO (see bottom comments for ESP32 changes)

int ledpin = 10;   // UNO: Pin 10~ | ESP32: GPIO 23 (or 25)
int btnpin = 2;    // UNO: Pin 2   | ESP32: GPIO 19 (do NOT use 34-39!)

void setup() {
  pinMode(btnpin, INPUT_PULLUP); // Unpressed = HIGH (1), Pressed = LOW (0)
  pinMode(ledpin, OUTPUT);
}

void loop() {
  int state = digitalRead(btnpin);
  if (state == HIGH) {
    digitalWrite(ledpin, LOW);   // Unpressed -> LED OFF
  } else {
    digitalWrite(ledpin, HIGH);  // Pressed   -> LED ON
  }
}

/* === PROJECT INSTRUCTIONS ===
 * 1. Uses internal pull-up resistor (INPUT_PULLUP), so NO external resistor is needed for the button.
 * 2. Inverted logic: Unpressed = HIGH (LED OFF), Pressed = LOW (LED ON).
 * 3. Always use a 220Ω resistor in series with the LED so it doesn't burn out.
 *
 * === ESP32 CHANGES ===
 * 1. Change `ledpin = 10;` to `ledpin = 23;` (or `25`).
 * 2. Change `btnpin = 2;` to `btnpin = 19;` (NEVER use GPIO 34-39 for INPUT_PULLUP—they lack pull-ups!).
 *
 * === PIN INSTRUCTIONS (UNO & ESP32) ===
 * Push Button Leg 1 ----------------------> UNO: Pin 2   | ESP32: GPIO 19
 * Push Button Diagonal Leg 2 -------------> UNO: GND     | ESP32: GND
 * LED Long Leg (+) -> 220Ω Resistor ------> UNO: Pin 10~ | ESP32: GPIO 23
 * LED Short Leg (-) ----------------------> UNO: GND     | ESP32: GND
 */
