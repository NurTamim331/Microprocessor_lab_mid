# Pendrive Ready `.ino` Code Pack

This folder holds clean, exam-ready `.ino` sketches that you can copy onto a pendrive and open directly in the Lab PC's Arduino IDE.

## File Conventions
- **Class-standard libraries**: Matches the exact libraries and coding style used in your CSE 4326 lab materials (`Adafruit_SSD1306`, `Adafruit_GFX`, `Wire`, `DHT`, `WiFi`, etc.).
- **Golden Pin Map**: Uses the conflict-free pins from [`../pin_cheat_sheet.md`](../pin_cheat_sheet.md) so you can combine components without rewriting pin numbers.
- **Bottom Pin Instructions**: Every `.ino` file includes a compact `/* === PIN INSTRUCTIONS (UNO & ESP32) === */` comment block at the very bottom of the file so you can wire the circuit quickly without opening any other file.

## Available Sketches

| File | Components Covered | Boards |
| :--- | :--- | :--- |
| [`01_led_blink_pwm.ino`](./01_led_blink_pwm.ino) | LED (Digital Blink + PWM `analogWrite` Fade) | UNO (`9~`) & ESP32 (`23`) |
| [`02_button_led_buzzer.ino`](./02_button_led_buzzer.ino) | Push Button (`INPUT_PULLUP`), LED, Buzzer | UNO (`2, 9~, 8`) & ESP32 (`19, 23, 27`) |
