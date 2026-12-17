# CSE 4326 Midterm Study Notes (English + সহজ বাংলায়)

A living, zero-to-exam beginner guide covering both **Arduino UNO** and **ESP32**. Every section gives clear intuition in English followed by a **সহজ বাংলায় (In Simple Bangla)** summary.

---

## Module 1: Breadboard, Power/GND, IDE & UNO vs ESP32 Basics

### 1.1 What Is a Microcontroller?
Think of a **microcontroller** (like the chip on an Arduino UNO or ESP32) as a tiny, self-contained computer on one chip. Unlike your laptop, it doesn't run Windows or browse the web—it runs **one loop forever** (`setup()` once at power-on, then `loop()` repeatedly) to read sensors and control hardware pins (`HIGH` = ON, `LOW` = OFF).

### 1.2 Voltage (`5V` / `3.3V`) and `GND` (Ground)
Electricity needs a **complete loop** to flow—just like water needs a pump and a return pipe:
- **`VCC` / `5V` / `3V3`**: The "push" (positive voltage) supplying power.
  - **Arduino UNO** operates at **`5V`** logic.
  - **ESP32** operates at **`3.3V`** logic (**never feed `5V` directly into an ESP32 GPIO input pin**—use `3.3V` or a voltage divider!).
  - On ESP32, the **`VIN`** pin outputs **`5V`** when plugged into USB (useful to power `5V` sensors like `HC-SR04` or `MQ-2`).
- **`GND` (Ground, `0V`)**: The return path. **Golden Rule — Common Ground**: Every sensor, LED, and breadboard rail must share a `GND` connection with the Arduino/ESP32, otherwise signals have no reference and won't work.

### 1.3 How a Breadboard Works Inside
A breadboard lets you connect wires and components **without soldering**. Underneath the plastic holes are hidden metal clips:
- **Top & Bottom Power Rails (`+` Red / `-` Blue)**: Connected **horizontally** along the whole row. (Note: on some long breadboards, there is a gap in the middle—check if the colored line breaks!). Usually `-` is used for `GND` and `+` for `5V`/`3.3V`.
- **Middle Terminal Strips (`a–e` and `f–j`)**: Each numbered row (e.g., `1a, 1b, 1c, 1d, 1e`) is connected **vertically** in a group of 5 holes.
- **The Center Ravine (Gap)**: Separates `a–e` from `f–j`. They are **NOT** connected across the middle gap—that's why chips/ESP32 boards straddle the center gap!

### 1.4 Arduino UNO vs ESP32 (Quick Comparison)

| Feature | Arduino UNO | ESP32 (30-Pin DevKit) |
| :--- | :--- | :--- |
| **Operating Logic Voltage** | **`5V`** | **`3.3V`** |
| **Analog Input (`analogRead`)** | `10-bit` (**`0 – 1023`**) | `12-bit` (**`0 – 4095`**) |
| **I2C Pins (OLED)** | **`A4` (`SDA`), `A5` (`SCL`)** | **`GPIO 21` (`SDA`), `GPIO 22` (`SCL`)** |
| **Built-in WiFi/Bluetooth** | No | **Yes** |
| **Upload Quirks** | Usually uploads directly | Sometimes need to **hold `BOOT` button** when IDE says `Connecting........_____.....` |

### 1.5 Arduino IDE Basics & Uploading Code
1. **Structure of every sketch**:
   - `void setup() { ... }` → runs **once** when powered on (set `pinMode`, `Serial.begin(9600)` or `115200`).
   - `void loop() { ... }` → runs **forever** in a cycle.
2. **Before clicking Upload (`→`)**:
   - **Tools → Board**: Pick `Arduino Uno` OR `ESP32 Dev Module` (or `DOIT ESP32 DEVKIT V1`).
   - **Tools → Port**: Pick the active `COM` port (unplug/replug USB if unsure which `COM` port is yours).
   - **Serial Monitor**: Match the baud rate (`9600` or `115200`) to `Serial.begin(...)` in your code, otherwise you'll see gibberish!

### সহজ বাংলায় (In Simple Bangla)
- **মাইক্রোকন্ট্রোলার কী?** এটি একটি ছোট কম্পিউটারের মতো চিপ, যা পাওয়ার দিলে একবার `setup()` চালায় এবং তারপর অনবরত `loop()` চালাতে থাকে।
- **ভোল্টেজ ও গ্রাউন্ড (`GND`)**: বিদ্যুৎ চলাচলের জন্য সার্কিট সম্পূর্ণ হতে হয়। **UNO `5V`-এ চলে, আর ESP32 `3.3V`-এ চলে** (ESP32-এর ইনপুট পিনে সরাসরি `5V` দিলে চিপ নষ্ট হতে পারে!)। সব সেন্সরের `GND` অবশ্যই বোর্ডের `GND`-এর সাথে যুক্ত রাখতে হবে (**Common GND**)।
- **ব্রেডবোর্ডের ভেতরের নিয়ম**:
  - ওপরের ও নিচের **`+` / `-` লাইনগুলো লম্বালম্বি (Horizontal)** যুক্ত থাকে (পাওয়ার ও GND দেওয়ার জন্য)।
  - মাঝখানের **`a–e` এবং `f–j` ঘরগুলো ছোট ছোট সারিতে (Vertical, ৫টি করে ছিদ্র)** যুক্ত থাকে। মাঝের ফাঁকা জায়গা (gap) দুই পাশকে আলাদা রাখে।
- **কোড আপলোড**: Arduino IDE-তে সঠিক **Board** এবং **COM Port** সিলেক্ট করে Upload করতে হয়। ESP32-তে `Connecting.....` আটকে গেলে বোর্ডের **`BOOT`** বাটনটি চেপে ধরে রাখলে কোড আপলোড হয়ে যায়।

---

## Module 2: Digital & PWM I/O (`LED`, `Push Button`, `Buzzer`)

### 2.1 Digital `OUTPUT`: `LED` & `Buzzer`
- **`pinMode(pin, OUTPUT);`**: Configures the pin to send voltage out.
- **`digitalWrite(pin, HIGH);`** = ON (`5V` UNO / `3.3V` ESP32). **`digitalWrite(pin, LOW);`** = OFF (`0V`).
- **LED Polarity & Resistor**:
  - **Long leg (`+` Anode)** → `220Ω` resistor → Signal Pin (**UNO: `9~`/`10~`**, **ESP32: `23`/`25`**).
  - **Short leg / flat edge (`-` Cathode)** → **`GND`**.
  - Never connect an LED directly without a `220Ω` resistor or it may burn out.
- **Buzzer**:
  - **Long leg (`+`)** → Signal Pin (**UNO: `8`**, **ESP32: `27`**); **Short leg (`-`)** → **`GND`**.
  - Active buzzer: `digitalWrite(pin, HIGH);` / `LOW`. Passive buzzer (or alarm tones): `tone(pin, freq);` and `noTone(pin);`.

### 2.2 PWM (`analogWrite`): Smooth LED Dimming
- **`analogWrite(pin, value)`** takes **`0` (OFF) to `255` (Max Brightness)**.
- **UNO**: Only pins marked **`~`** (`3~, 5~, 6~, 9~, 10~, 11~`) support PWM (`9~` & `10~` are in our Golden Pin Map).
- **ESP32**: Supports `analogWrite(pin, 0–255)` on output GPIOs like `23` and `25`.

### 2.3 Digital `INPUT_PULLUP`: `Push Button`
- Wire one leg to Signal Pin (**UNO: `2`**, **ESP32: `19`**) and the diagonally opposite leg to **`GND`** (no external resistor needed!).
- **`pinMode(btnPin, INPUT_PULLUP);`** enables an internal resistor that **pulls the pin UP to `HIGH` when unpressed**.
- **Inverted Logic**:
  - **Not pressed** → `digitalRead(btnPin)` = **`HIGH` (`1`)**
  - **Pressed** → connects pin to `GND`, so `digitalRead(btnPin)` = **`LOW` (`0`)**
- *ESP32 Trap*: Never use `GPIO 34–39` for `INPUT_PULLUP`—they lack internal pull-up resistors.

### সহজ বাংলায় (In Simple Bangla)
- **LED ও Buzzer (`OUTPUT`)**: লম্বা পা (`+`) পিনে (LED-তে `220Ω` রেজিস্টরসহ) আর ছোট পা (`-`) **`GND`**-তে লাগাবে। `digitalWrite(pin, HIGH)` দিলে অন হয়, `LOW` দিলে অফ হয়।
- **PWM (`analogWrite`)**: `0` থেকে `255` মান দিয়ে LED-এর আলো কমানো-বাড়ানো যায়। UNO-তে শুধু **`~` চিহ্নযুক্ত পিনে** (যেমন `9~`, `10~`) এটি কাজ করে।
- **Push Button (`INPUT_PULLUP`)**:
  - *"PULL-UP"* মানেই হলো **বাটন না চাপলে পিনটি `HIGH` (`1`) অবস্থায় টেনে ধরে রাখে**।
  - আর বাটন **চাপলে `GND`-এর সাথে যুক্ত হয়ে `LOW` (`0`)** হয়ে যায়। তাই কোডে লিখতে হয় `if (digitalRead(btnPin) == LOW)`।

---

## Upcoming Modules (Queued)

- **Module 3**: Digital & Pulse Sensors (`IR Obstacle`, `Sonar HC-SR04`) — *Coming next*
- **Module 4**: Analog & Math Sensors (`MQ-2 Gas` Raw ADC + `PPM` Formula)
- **Module 5**: I2C `0.96" OLED` Display + Cross-Board Combined Systems
- **Module 6**: *(Safety Bonus)* `DHT11` + ESP32 WiFi & XAMPP
