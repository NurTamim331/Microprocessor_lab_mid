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
| [`03_mini_p1_dht11_oled_buzzer.ino`](./03_mini_p1_dht11_oled_buzzer.ino) | **Mini Project 1**: DHT11 Temp/Humidity + OLED + Buzzer | ESP32 (`4, 21/22, 18`) + UNO notes |
| [`04_mini_p2_mq_gas_oled_buzzer.ino`](./04_mini_p2_mq_gas_oled_buzzer.ino) | **Mini Project 2**: MQ-9/MQ-2 Gas Leak + Bar Graph OLED + Buzzer | ESP32 (`34, 21/22, 18`) + UNO notes |
| [`05_mini_p3_ir_counter_oled_buzzer.ino`](./05_mini_p3_ir_counter_oled_buzzer.ino) | **Mini Project 3**: IR Proximity Counter + Limit Alert OLED + Buzzer | ESP32 (`14, 21/22, 18`) + UNO notes |
| [`06_mini_p4_smart_safety_monitor.ino`](./06_mini_p4_smart_safety_monitor.ino) | **Mini Project 4**: Combined Smart Room Safety Monitor (All Sensors) | ESP32 (`4, 34, 14, 21/22, 18`) + UNO notes |
| [`07_sonar_oled_distance.ino`](./07_sonar_oled_distance.ino) | Sonar (`HC-SR04`) Distance on `0.96" OLED` + Serial Monitor | UNO (`5, 6, A4/A5`) + ESP32 notes (`5, 18, 21/22`) |
| [`08_button_led.ino`](./08_button_led.ino) | Push Button (`INPUT_PULLUP`) + LED only (Standalone) | UNO (`2, 10~`) + ESP32 notes (`19, 23`) |
