# "No-Diagram" Golden Pin Cheat Sheet (Arduino UNO & ESP32)

In the exam, you won't have a printed pinout diagram—only the **physical board** in your hand and the labels silk-screened on the PCB. Memorize this **single conflict-free Golden Pin Map** once, and you can wire any single component or 4–5 components together without collisions.

---

## 0. The 4-Bucket Rule (Component → Pin Type)

You **do not** have to memorize 16 random numbers! Most sensors only care about the **type** of pin—as long as your physical wire matches the pin number in your code. Only **2 components** are picky:

| Bucket | Components | Rule on **Arduino UNO** | Rule on **ESP32** |
| :--- | :--- | :--- | :--- |
| **1. I2C Screen** *(Strict — NO choice)* | **OLED** (`SDA`, `SCL`) | **Must be `A4` (`SDA`) & `A5` (`SCL`)** | **Must be `21` (`SDA`) & `22` (`SCL`)** |
| **2. Analog Sensors** *(Need `ADC`)* | **MQ-2 Gas** (`A0` pin) | **Any `A0–A5`** *(use `A0–A3` so `A4/A5` stay free for OLED)* | **Any `ADC1` (`32–39`)** *(use `34`; avoid `ADC2` because WiFi breaks it)* |
| **3. Fading / Brightness** *(Need `PWM`)* | **LED** *(if fading)* | **Any `~` tilde pin** (`3~, 5~, 6~, 9~, 10~, 11~`) | **Any normal output GPIO** *(just NOT `34–39`)* |
| **4. Everything Else** *(Standard Digital)* | **Button, IR, Sonar, Buzzer, DHT11, ON/OFF LED** | **Any pin `2–13`** *(skip `0, 1`)* | **Any safe GPIO** *(e.g. `4, 5, 13, 14, 18, 19, 23, 25, 26, 27, 32, 33`)* |

> [!TIP]
> **Remember only two pairs:** **OLED** (`A4/A5` on UNO, `21/22` on ESP32) and **MQ-2 Analog** (`A0` on UNO, `34` on ESP32). Everything else goes on any safe digital pin—just match the number in `#define` / `int pin = ...`!

---

## 1. The Conflict-Free Golden Pin Map

| Component / Signal | Arduino UNO (`5V` Logic) | ESP32 30-Pin DevKit (`3.3V` Logic) | Why These Exact Pins? |
| :--- | :--- | :--- | :--- |
| **OLED (`SDA` / `SCL`)** | **`A4` (`SDA`) / `A5` (`SCL`)** | **`GPIO 21` (`SDA`) / `GPIO 22` (`SCL`)** | Hardware I2C defaults (`&Wire`) — **#1 pair to memorize!** |
| **MQ-2 Gas (`A0` Analog)** | **`A0`** (`0–1023`, `5V` ref) | **`GPIO 34`** (`0–4095`, `3.3V` ref, `ADC1`) | `ADC1` input-only on ESP32 (safe with WiFi; use `10kΩ/20kΩ` divider if `5V` sensor) |
| **Push Button** | **Pin `2`** (`INPUT_PULLUP`) | **`GPIO 19`** (`INPUT_PULLUP`) | Has internal pull-up (`GPIO 34–39` on ESP32 do **not**!) |
| **IR Obstacle (`OUT`)** | **Pin `4`** (`INPUT`, Active-LOW) | **`GPIO 14`** (`INPUT`, Active-LOW) | Matches class `report -3` & `Mini Projects.pdf` |
| **Sonar `HC-SR04` (`Trig` / `Echo`)** | **Pin `5` (`Trig`) / Pin `6` (`Echo`)** | **`GPIO 5` (`Trig`) / `GPIO 18` (`Echo`)** | Matches `Report-2` on ESP32; consecutive `5 & 6` on UNO |
| **Buzzer (`+` Long Leg)** | **Pin `8`** (`OUTPUT`) | **`GPIO 27`** (`OUTPUT`) | Matches `report -3`; works with `digitalWrite()` & `tone()` |
| **LED 1 / LED 2 (`+` Long Leg)** | **Pin `9~` / Pin `10~`** | **`GPIO 23` / `GPIO 25`** | PWM-capable (`analogWrite` fading) + matches Week 3 ESP32 LED code |
| **DHT11 (`DATA` — Bonus)** | **Pin `7`** | **`GPIO 4`** | Matches `Mini Projects.pdf` |

---

## 2. How to Read the Physical Board (No Diagram Needed)

### Arduino UNO
- **Digital Pins (Top/Right header)**: Labeled `0` to `13`. Pins with a **`~`** (tilde) like `3~, 5~, 6~, 9~, 10~, 11~` support **PWM** (`analogWrite`).
- **Analog Pins (Bottom/Left header)**: Labeled `A0` to `A5`. Notice `A4` and `A5` are **hidden I2C pins** (they are NOT labeled `SDA`/`SCL` on most UNO clones, so memorize: **`A4 = SDA, A5 = SCL`**).
- **Power Pins**: `5V`, `3.3V`, `GND` (multiple `GND` pins exist—all are connected together).

### ESP32 30-Pin DevKit
- **PCB Labels**: Usually labeled `D2`, `D4`, `D5`, `D18`, `D19`, `D21`, `D22`, `D23`, `D25`, `D27`, `D34` (or `G21`, `21`, etc.). In code, you just write the number (e.g., `21` for `D21`).
- **Power Pins**:
  - **`VIN`**: `5V` from the USB cable! (Use `VIN` to power `5V`-only sensors like `HC-SR04` or `MQ-2` when running on USB).
  - **`3V3`**: `3.3V` regulated output (use for OLED, DHT11, IR sensor, or ESP32-safe inputs).
  - **`GND`**: Ground.

---

## 3. Forbidden Pins & Hardware Traps (Never Touch!)

| Board | Forbidden / Trap Pins | Why? |
| :--- | :--- | :--- |
| **Arduino UNO** | **`0` (`RX`) & `1` (`TX`)** | Used by USB for `Serial.print()` and uploading code. Using them breaks Serial Monitor & uploads! |
| **ESP32** | **`TX0` (`GPIO 1`) & `RX0` (`GPIO 3`)** | Same as UNO `0/1` — reserved for USB Serial & code upload. |
| **ESP32** | **`GPIO 12` (Boot Strapping Pin)** | If pulled HIGH during boot/upload, ESP32 can fail to boot or flash! |
| **ESP32** | **`GPIO 34, 35, 36 (VP), 39 (VN)`** | **Input-only** AND **no internal pull-up** (`INPUT_PULLUP` won't work!). Great for `MQ-2` analog read (`34`), bad for buttons/LEDs. |
| **ESP32** | **`ADC2` pins (`0, 2, 4, 12–15, 25–27`)** | Cannot be used for `analogRead()` while **WiFi is ON**. Always use **`ADC1`** (`32–39`) for analog sensors! |

---

## 4. Easy Memory Mnemonics

1. **OLED I2C**:
   - **UNO**: *"Alphabetical `A4` = `SDA`, `A5` = `SCL`"* (`4` comes before `5`; `D` in SDA comes before `L` in SCL? Think: **`A4` = Data (`SDA`), `A5` = Clock (`SCL`)**).
   - **ESP32**: *"21-22 Blackjack I2C"* → **`21` = `SDA`, `22` = `SCL`**.
2. **Component Polarity (Which leg is `+` vs `-`?)**:
   - **LED**: **Long leg = `+` (Anode)** → goes to Pin (via `220Ω` resistor). **Short leg / flat edge = `-` (Cathode)** → goes to `GND`.
   - **Buzzer**: **Long leg / `+` mark on top = `+`** → goes to Pin. **Short leg = `-`** → goes to `GND`.
   - **Sensors (IR, Sonar, MQ-2, OLED)**: Read the printed pins (`VCC` → power, `GND` → `GND`, `OUT`/`Echo`/`A0`/`SDA`/`SCL` → signal pin).

---

## সহজ বাংলায় (In Simple Bangla)

- **পরীক্ষায় কোনো পিন ডায়াগ্রাম থাকবে না**, তাই বোর্ডের গায়ে লেখা নাম দেখেই পিন চিনতে হবে।
- **সব পিন নম্বর মুখস্থ করার দরকার নেই—শুধু কাজের ধরন মনে রাখো**:
  1. **OLED ডিসপ্লে (I2C — ফিক্সড)**: UNO-তে **`A4` (SDA), `A5` (SCL)** এবং ESP32-তে **`21` (SDA), `22` (SCL)** — এই দুটো মুখস্থ রাখতেই হবে!
  2. **Analog সেন্সর (`MQ-2`)**: UNO-তে **`A0–A3`** আর ESP32-তে **`32–39`** (যেমন `34`)।
  3. **বাকি সব (Button, IR, Sonar, Buzzer, LED, DHT11)**: যেকোনো সাধারণ ডিজিটাল পিনে লাগানো যায়—শুধু কোডের পিন নম্বর আর আসল তার যেন একই হয়।
  4. **ভুলেও ধরবে না (Forbidden Pins)**: UNO-তে **`0, 1`** এবং ESP32-তে **`TX0, RX0, GPIO 12`** ব্যবহার করবে না। ESP32-তে **34–39** শুধু ইনপুটের জন্য (এতে `INPUT_PULLUP`, LED বা Buzzer কাজ করে না)।
  5. **Common GND**: সব সেন্সর ও ব্রেডবোর্ডের `GND` অবশ্যই বোর্ডের `GND`-এর সাথে যুক্ত থাকতে হবে।
