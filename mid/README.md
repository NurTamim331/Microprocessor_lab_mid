# CSE 4326: Microprocessors & Microcontrollers — Lab Midterm Hub

Welcome to your zero-to-exam preparation hub! Everything here is designed so you can wire any of the **7 core components** (plus bonus DHT11/WiFi) on **either Arduino UNO or 30-pin ESP32 DevKit** without needing a board pinout diagram in the exam.

---

## Study Roadmap (Modules 1–6)

| Module | Topic | Status | Notes & Code |
| :--- | :--- | :--- | :--- |
| **Module 1** | Breadboard, Power/GND, IDE & UNO vs ESP32 Basics | Done | [Bilingual Notes](./midterm_bilingual_notes.md#module-1-breadboard-powergnd-ide--uno-vs-esp32-basics) |
| **Module 2** | Digital & PWM I/O (`LED`, `Push Button`, `Buzzer`) | Done | [Bilingual Notes](./midterm_bilingual_notes.md#module-2-digital--pwm-io-led-push-button-buzzer) · [`01_led_blink_pwm.ino`](./pendrive_codes/01_led_blink_pwm.ino) · [`02_button_led_buzzer.ino`](./pendrive_codes/02_button_led_buzzer.ino) |
| **Module 3** | Digital & Pulse Sensors (`IR Obstacle`, `Sonar HC-SR04`) | Done | [Bilingual Notes](./midterm_bilingual_notes.md#module-3-digital--pulse-sensors-ir-obstacle-sonar-hc-sr04) |
| **Module 4** | Analog & Math Sensors (`MQ-2 Gas` Raw ADC + `PPM` Formula) | Done | [Bilingual Notes](./midterm_bilingual_notes.md#module-4-analog--math-sensors-mq-2-gas-raw-adc--ppm-formula) |
| **Module 5** | I2C `0.96" OLED` Display + Cross-Board Combined Systems | Done | [Bilingual Notes](./midterm_bilingual_notes.md#module-5-i2c-096-oled-display--cross-board-combined-systems) |
| **Module 6** | *(Safety Bonus)* `DHT11` + ESP32 WiFi & XAMPP | Done | [Bilingual Notes](./midterm_bilingual_notes.md#module-6-safety-bonus-dht11--esp32-wifi--xampp) |

---

## Quick Links

- **Pin Memorization Sheet ("No-Diagram" Exam Guide)**: [`pin_cheat_sheet.md`](./pin_cheat_sheet.md)
- **Living Bilingual Notes (English + সহজ বাংলায়)**: [`midterm_bilingual_notes.md`](./midterm_bilingual_notes.md)
- **Pendrive Ready `.ino` Code Pack**: [`pendrive_codes/README.md`](./pendrive_codes/README.md)
- **Class Lab Materials**: [`lab_materials/`](./lab_materials/)
- **Class Lab Reports**: [`lab_reports/`](./lab_reports/)

---

## Weak-Spots & Exam Traps Log

*(We will record anything tricky you encounter during lessons or quizzes here so you can review them in 2 minutes before the exam.)*

- [ ] Remember: **Common GND** — every external sensor/breadboard ground must connect back to the board's `GND`.
- [ ] Remember: **ESP32 `BOOT` button** — hold if Arduino IDE gets stuck on `Connecting........_____.....`.
- [ ] Remember: **`INPUT_PULLUP` is inverted** — **Unpressed = `HIGH` (`1`)**, **Pressed = `LOW` (`0`)**!
