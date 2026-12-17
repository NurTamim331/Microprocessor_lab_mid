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

## Module 3: Digital & Pulse Sensors (`IR Obstacle`, `Sonar HC-SR04`)

### 3.1 `INPUT` vs `OUTPUT` Pins (The Golden Rule)
- **`OUTPUT` pin** (Mouth): The board **pushes voltage** (`HIGH` = `5V`/`3.3V`, `LOW` = `0V`) using `digitalWrite()` / `analogWrite()`. Used for LEDs, Buzzers, and Sonar `Trig`.
- **`INPUT` pin** (Ear / Voltmeter): The board **does NOT send voltage**—it passively **reads** whatever voltage a sensor/button puts on the wire using `digitalRead()`, `analogRead()`, or `pulseIn()`.
- **Safety Rule**: Never wire a sensor's output directly to a board `OUTPUT` pin (`OUTPUT` ↔ `OUTPUT` causes a short-circuit tug-of-war).

### 3.2 `IR Obstacle Sensor` (Digital "Yes / No" Eye)
- **How it works**: The clear/white LED emits infrared (IR) light; the dark receiver (photodiode) detects reflected light. An onboard comparator chip (`LM393`) compares it to the threshold set by the **blue potentiometer screw** and drives `OUT`.
- **Golden Pins**:
  - **UNO**: `VCC → 5V`, `GND → GND`, `OUT → Pin 4`
  - **ESP32**: `VCC → 3V3`, `GND → GND`, `OUT → GPIO 14`
- **Active-LOW Logic (#1 Exam Trap)**:
  - **Obstacle detected** → `digitalRead(irPin) == LOW` (`0`)
  - **Clear (nothing in front)** → `digitalRead(irPin) == HIGH` (`1`)

### 3.3 `Sonar HC-SR04` (Exact Distance in cm)
- **How it works**: Like a bat! Arduino sends a `10 µs` pulse on `Trig` (`OUTPUT`), then uses `pulseIn(echoPin, HIGH, 30000)` on `Echo` (`INPUT`) to measure the **round-trip** time in microseconds (`µs`).
- **Golden Pins**:
  - **UNO**: `VCC → 5V`, `GND → GND`, `Trig → Pin 5`, `Echo → Pin 6`
  - **ESP32**: `VCC → VIN` (`5V`), `GND → GND`, `Trig → GPIO 5`, `Echo → GPIO 18` *(ideally with a `1kΩ/2kΩ` voltage divider on `Echo`)*
- **Formula** (speed of sound $\approx 0.034\text{ cm/µs}$, divided by $2$ for round-trip):
  $$\text{distance (cm)} = \frac{\text{duration} \times 0.034}{2}$$
- **Timeout Tip**: Passing `30000` (`30 ms`) to `pulseIn(echoPin, HIGH, 30000)` prevents the code from freezing for 1 second when nothing is in range (returns `0` on timeout).

### সহজ বাংলায় (In Simple Bangla)
- **`INPUT` বনাম `OUTPUT`**: `OUTPUT` পিন বোর্ড থেকে ভোল্টেজ **পাঠায়**, আর `INPUT` পিন কোনো ভোল্টেজ পাঠায় না—শুধু সেন্সরের ভোল্টেজ **মাপে/শোনে**। সেন্সরের আউটপুট ভুলেও বোর্ডের `OUTPUT` পিনে লাগাবে না।
- **IR Obstacle Sensor**: সাদা LED আলো ছোড়ে, কালো রিসিভার ফিরে আসা আলো ধরে, আর বোর্ডের চিপ নীল স্ক্রু-এর সাথে মিলিয়ে `OUT` পিনে সিগন্যাল দেয়।
  - **Active-LOW নিয়ম**: সামনে বাধা **থাকলে `LOW` (`0`)**, আর ফাঁকা **থাকলে `HIGH` (`1`)**। (UNO: `4`, ESP32: `14`)।
- **Sonar `HC-SR04`**: `Trig` (`OUTPUT`) দিয়ে `10 µs` শব্দ ছোড়ে, আর `Echo` (`INPUT`) দিয়ে `pulseIn()`-এর মাধ্যমে ফিরে আসার মোট সময় মাপে।
  - সূত্র: **$\text{distance} = (\text{duration} \times 0.034) / 2$** (শব্দ গিয়ে ফিরে আসে বলে `2` দিয়ে ভাগ)। (UNO: `5, 6`, ESP32: `5, 18`, পাওয়ার `5V`/`VIN`)।

---

## Module 4: Analog & Math Sensors (`MQ-2 Gas` Raw ADC + `PPM` Formula)

### 4.1 What Is `MQ-2` & How Does It Detect Gas?
- **Electronic Nose**: Detects smoke and flammable gases (LPG, methane, CO, alcohol). Has an internal **heater** (needs a warm-up `delay` in `setup()`).
- **Hardware Reaction**: In clean air, sensor resistance $R_S$ is **high**. When gas/smoke touches it, **$R_S$ drops**, so voltage at `A0` goes **UP** (`analogRead()` goes **UP**!).
- **Golden Pins**:
  - **UNO**: `VCC → 5V`, `GND → GND`, `A0 → A0` (`0–1023`, `10-bit`)
  - **ESP32**: `VCC → VIN` (`5V`), `GND → GND`, `A0 → GPIO 34` (`0–4095`, `12-bit`, **`ADC1`** — safe with WiFi; use `10kΩ/20kΩ` voltage divider if `VCC=5V`).

### 4.2 Two Ways to Code Gas Detection
1. **Simple Raw Threshold**: Compare `analogRead(mq2Pin)` directly (e.g., `> 400` on UNO, `> 1500` on ESP32) to turn ON LED/Buzzer.
2. **Class `PPM` Formula (4-Step Pipeline)** using `RL = 10`, `Ro = 20`, `m = -0.263`, `b = 0.42`:
   - **Step 1 (ADC → Voltage)**: `VRL = sensorValue * (5.0 / 1023.0)` on UNO, or `(3.3 / 4095.0)` on ESP32.
   - **Step 2 (Voltage → $R_S$)**: $R_S = \left(\frac{5.0 \times R_L}{V_{RL}}\right) - R_L$
   - **Step 3 (Fresh-Air Ratio)**: $\text{ratio} = R_S / R_0$
   - **Step 4 (`PPM` from Log-Log Line)**: `ppm = pow(10, ((log10(ratio) - b) / m));`
   - **Detection Decision**: `if (ppm > 300.0)` → turn ON LED & Buzzer!

### সহজ বাংলায় (In Simple Bangla)
- **`MQ-2` কীভাবে গ্যাস বোঝে**: এর ভেতরে একটি ছোট হিটার আছে। বাতাসে গ্যাস বা ধোঁয়া এলে এর রোধ ($R_S$) **কমে যায়**, ফলে `A0` পিনে ভোল্টেজ ও `analogRead()`-এর মান **বেড়ে যায়**।
- **UNO বনাম ESP32**: UNO-তে `10-bit` (`0–1023`, `5.0V`) আর ESP32-তে `12-bit` (`0–4095`, `3.3V`) ব্যবহার করতে হয়—অর্থাৎ `5.0 / 1023.0` বদলে `3.3 / 4095.0` লিখতে হবে।
- **গ্যাস অ্যালার্ম**: শুধু `ppm` বের করলেই অ্যালার্ম বাজে না—`if (ppm > 300.0)` দিয়ে LED ও Buzzer অন করতে হয়।
- **পিন**: UNO-তে **`A0`**, আর ESP32-তে **`GPIO 34`** (`ADC1` পিন, যা WiFi চালু থাকলেও কাজ করে)।

---

## Upcoming Modules (Queued)

- **Module 5**: I2C `0.96" OLED` Display + Cross-Board Combined Systems — *Coming next*
- **Module 6**: *(Safety Bonus)* `DHT11` + ESP32 WiFi & XAMPP
