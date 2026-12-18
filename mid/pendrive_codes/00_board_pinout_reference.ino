/*
 * ============================================================================
 *  BOARD PINOUT & GOLDEN WIRING REFERENCE (ESP32 & ARDUINO UNO)
 *  All Golden Pins from our lessons are marked with [*] (Zero Conflicts!)
 * ============================================================================
 *
 *  --------------------------------------------------------------------------
 *  1) ESP32 30-PIN DEVKIT (ESP-WROOM-32) — Antenna at TOP, USB at BOTTOM
 *  --------------------------------------------------------------------------
 *                               [ ANTENNA ]
 *                        +-----------------------+
 *      RESET / EN   ---  | EN               D23  | <-- [*] LED 1 (+ via 220R)
 *      ADC0 (In-only)--  | VP  (GPIO36)     D22  | <-- [*] OLED SCL (I2C)
 *      ADC3 (In-only)--  | VN  (GPIO39)     TXD  | --- [AVOID] USB Serial TX
 *  [*] MQ-2 GAS A0  -->  | D34 (GPIO34)     RXD  | --- [AVOID] USB Serial RX
 *      ADC7 (In-only)--  | D35 (GPIO35)     D21  | <-- [*] OLED SDA (I2C)
 *      ADC4 / TOUCH9 --  | D32 (GPIO32)     D19  | <-- [*] PUSH BUTTON (PULLUP)
 *      ADC5 / TOUCH8 --  | D33 (GPIO33)     D18  | <-- [*] SONAR ECHO (1k/2k div)
 *  [*] LED 2 (+ 220R)->  | D25 (GPIO25)     D5   | <-- [*] SONAR TRIG
 *      ADC19         --  | D26 (GPIO26)     D17  | --- (U2:TXD - Free)
 *  [*] BUZZER (+)   -->  | D27 (GPIO27)     D16  | --- (U2:RXD - Free)
 *  [*] IR OBSTACLE  -->  | D14 (GPIO14)     D4   | <-- [*] DHT11 DATA (Bonus)
 *      [AVOID BOOT] ---  | D12 (GPIO12)     D2   | --- (Onboard Blue LED)
 *      ADC14 / TOUCH4--  | D13 (GPIO13)     D15  | --- (ADC13 - Free)
 *  [*] COMMON GND   -->  | GND              GND  | <-- [*] COMMON GND
 *  [*] 5V (MQ2/Sonar)->  | VIN              3V3  | <-- [*] 3.3V (OLED/IR/DHT11)
 *                        +---------[ USB ]-------+
 *
 *  --------------------------------------------------------------------------
 *  2) ARDUINO UNO R3 — Barrel Jack & USB-B at TOP (~ = PWM Supported)
 *  --------------------------------------------------------------------------
 *                     [7-12V JACK]        [USB-B]
 *                        +-----------------------+
 *      Not Connected --  | NC               SCL  | --- (Same as A5 - I2C)
 *      I/O Ref       --  | IOREF            SDA  | --- (Same as A4 - I2C)
 *      Reset         --  | RESET           AREF  | --- Analog Ref
 *      3.3V Output   --  | 3.3V             GND  | <-- [*] COMMON GND
 *  [*] ALL SENSORS   --> | 5V                13  | --- (Onboard LED / SCK)
 *  [*] COMMON GND    --> | GND               12  | --- (SPI MISO)
 *  [*] COMMON GND    --> | GND              ~11  | --- (PWM / MOSI)
 *      7-12V Input   --  | Vin              ~10  | <-- [*] LED 2 (+ via 220R)
 *                        |                   ~9  | <-- [*] LED 1 (+ via 220R)
 *                        |                    8  | <-- [*] BUZZER (+)
 *                        |                    7  | <-- [*] DHT11 DATA (Bonus)
 *  [*] MQ-2 GAS A0   --> | A0                ~6  | <-- [*] SONAR ECHO
 *      Analog In 1   --  | A1                ~5  | <-- [*] SONAR TRIG
 *      Analog In 2   --  | A2                 4  | <-- [*] IR OBSTACLE OUT
 *      Analog In 3   --  | A3                ~3  | --- (PWM / Interrupt 1)
 *  [*] OLED SDA (I2C)--> | A4                 2  | <-- [*] PUSH BUTTON (PULLUP)
 *  [*] OLED SCL (I2C)--> | A5            TX-> 1  | --- [AVOID] USB Serial TX
 *                        |               RX<- 0  | --- [AVOID] USB Serial RX
 *                        +-----------------------+
 *
 * ============================================================================
 *  COMPLETE GOLDEN PIN MAP (ESP32 & ARDUINO UNO — ZERO CONFLICTS)
 * ============================================================================
 *  Component / Signal        | Arduino UNO (5V) | ESP32 (3.3V)       | Notes
 *  --------------------------|------------------|--------------------|------------------------
 *  OLED (SDA / SCL)          | A4 / A5          | GPIO 21 / GPIO 22  | I2C default (&Wire)
 *  MQ-2 Gas (A0 Analog)      | A0               | GPIO 34 (ADC1)     | Safe with WiFi; 10k/20k div
 *  Push Button               | Pin 2            | GPIO 19            | INPUT_PULLUP (LOW=press)
 *  IR Obstacle (OUT)         | Pin 4            | GPIO 14            | INPUT (LOW=obstacle)
 *  Sonar HC-SR04 (Trig/Echo) | Pin 5 / Pin 6    | GPIO 5 / GPIO 18   | Power 5V / VIN
 *  Buzzer (+ Long Leg)       | Pin 8            | GPIO 27            | OUTPUT / tone()
 *  LED 1 / LED 2 (+ 220 ohm) | Pin 9~ / Pin 10~ | GPIO 23 / GPIO 25  | PWM capable (analogWrite)
 *  DHT11 (DATA - Bonus)      | Pin 7            | GPIO 4             | Power 5V (UNO) / 3V3 (ESP)
 *
 * ============================================================================
 *  CRITICAL HARDWARE TRAPS TO AVOID:
 * ============================================================================
 *  - UNO Forbidden   : Pins 0 (RX) & 1 (TX) -> breaks Serial & Code Upload!
 *  - ESP32 Forbidden : TXD (1), RXD (3) -> breaks Serial & Code Upload!
 *                    : D12 (GPIO 12) -> boot/upload fails if pulled HIGH!
 *  - ESP32 Input-Only: VP(36), VN(39), D34, D35 -> NO OUTPUT, NO INPUT_PULLUP!
 *  - ESP32 WiFi+ADC  : ADC2 (0,2,4,12-15,25-27) breaks with WiFi; use ADC1 (32-39)!
 * ============================================================================
 */

void setup() {
  // Reference-only file (empty sketch so it compiles cleanly in Arduino IDE)
}

void loop() {
}
