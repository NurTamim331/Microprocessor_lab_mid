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

### 2.4 Working Code: `Push Button` + `LED` + `Buzzer` (UNO & ESP32)
```cpp
#define BTN_PIN 19     // Change to 2 for UNO, keep 19 for ESP32
#define LED_PIN 23     // Change to 9 for UNO, keep 23 for ESP32
#define BUZZ_PIN 27    // Change to 8 for UNO, keep 27 for ESP32

void setup() {
  Serial.begin(9600);
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZ_PIN, OUTPUT);
}

void loop() {
  int btnState = digitalRead(BTN_PIN);

  if (btnState == LOW) { // Pressed (Active-LOW)
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZ_PIN, HIGH);
    Serial.println("Button PRESSED -> LED & Buzzer ON");
  } else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZ_PIN, LOW);
    Serial.println("Button Released -> OFF");
  }
  delay(150);
}
/* === PIN INSTRUCTIONS (UNO & ESP32) ===
   Button -> Pin 2 (UNO) / GPIO 19 (ESP32), other leg -> GND
   LED    -> 220Ω -> Pin 9~ (UNO) / GPIO 23 (ESP32), short leg -> GND
   Buzzer -> Pin 8 (UNO) / GPIO 27 (ESP32), short leg -> GND */
```

### সহজ বাংলায় (In Simple Bangla)
- **LED ও Buzzer (`OUTPUT`)**: লম্বা পা (`+`) পিনে (LED-তে `220Ω` রেজিস্টরসহ) আর ছোট পা (`-`) **`GND`**-তে লাগাবে। `digitalWrite(pin, HIGH)` দিলে অন হয়, `LOW` দিলে অফ হয়।
- **PWM (`analogWrite`)**: `0` থেকে `255` মান দিয়ে LED-এর আলো কমানো-বাড়ানো যায়। UNO-তে শুধু **`~` চিহ্নযুক্ত পিনে** (যেমন `9~`, `10~`) এটি কাজ করে।
- **Push Button (`INPUT_PULLUP`)**:
  - *"PULL-UP"* মানেই হলো **বাটন না চাপলে পিনটি `HIGH` (`1`) অবস্থায় টেনে ধরে রাখে**।
  - আর বাটন **চাপলে `GND`-এর সাথে যুক্ত হয়ে `LOW` (`0`)** হয়ে যায়। তাই কোডে লিখতে হয় `if (digitalRead(btnPin) == LOW)`।

---

## Module 3: Digital & Pulse Sensors (`IR Obstacle`, `Sonar HC-SR04`)

### 3.1 IR Obstacle Sensor (Active-LOW Digital Input)
An **IR (Infrared) Obstacle Sensor** shines invisible IR light forward. When an object is in front of it, the IR light bounces back to the receiver.
- **Pins**: `VCC` (`3.3V` or `5V`), `GND`, `OUT` → **UNO: Pin `4`**, **ESP32: `GPIO 14`**.
- **Code**: `pinMode(irPin, INPUT);` and `int state = digitalRead(irPin);`
- **Active-LOW Logic (Important!)**:
  - **Obstacle detected** → `digitalRead(irPin)` = **`LOW` (`0`)** *(onboard LED turns ON)*
  - **Path clear** → `digitalRead(irPin)` = **`HIGH` (`1`)**
- *Tip*: Turn the small blue potentiometer screw on the sensor if it's always `LOW` or not detecting—it adjusts the sensing distance.

**Working Code (`IR Obstacle` → Serial Monitor):**
```cpp
#define IR_PIN 14      // Change to 4 for UNO, keep 14 for ESP32

void setup() {
  Serial.begin(9600);
  pinMode(IR_PIN, INPUT);
}

void loop() {
  int state = digitalRead(IR_PIN);
  if (state == LOW) {
    Serial.println("Obstacle DETECTED! (LOW)");
  } else {
    Serial.println("Path Clear (HIGH)");
  }
  delay(200);
}
/* === PIN INSTRUCTIONS (UNO & ESP32) ===
   IR Sensor: VCC -> 3.3V/5V | GND -> GND | OUT -> Pin 4 (UNO) / GPIO 14 (ESP32) */
```

### 3.2 Ultrasonic Sonar `HC-SR04` (Timed Pulse)
The `HC-SR04` measures distance like a bat: it sends an ultrasonic sound wave (`Trig`) and times how long the echo takes to bounce back (`Echo`).
- **Pins**:
  - `VCC` → **`5V`** on UNO, or **`VIN` (`5V` from USB)** on ESP32 *(HC-SR04 needs `5V` to work reliably)*.
  - `GND` → **`GND`**
  - `Trig` → **UNO: Pin `5`**, **ESP32: `GPIO 5`** (`OUTPUT`)
  - `Echo` → **UNO: Pin `6`**, **ESP32: `GPIO 18`** (`INPUT`) — *Note: On ESP32, `Echo` outputs `5V`; use a `1kΩ / 2kΩ` voltage divider if protecting `GPIO 18` for long runs.*
- **How to Trigger & Measure**:
  1. Send a clean `10 µs` pulse on `Trig`:
     ```cpp
     digitalWrite(trigPin, LOW);  delayMicroseconds(2);
     digitalWrite(trigPin, HIGH); delayMicroseconds(10);
     digitalWrite(trigPin, LOW);
     ```
  2. Measure round-trip time in microseconds:
     ```cpp
     long duration = pulseIn(echoPin, HIGH);
     float distanceCm = (duration * 0.034) / 2.0;
     ```
  - **Why divide by 2?** Sound travels to the object **and back** (`0.034 cm/µs` is the speed of sound), so one-way distance is half the round-trip!

**Working Code (`HC-SR04` → Serial Monitor):**
```cpp
#define TRIG_PIN 5     // 5 on both UNO and ESP32
#define ECHO_PIN 18    // Change to 6 for UNO, keep 18 for ESP32

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  float distanceCm = (duration * 0.034) / 2.0;

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");
  delay(300);
}
/* === PIN INSTRUCTIONS (UNO & ESP32) ===
   HC-SR04: VCC -> 5V (UNO) / VIN (ESP32) | GND -> GND
            Trig -> Pin 5 (UNO/ESP32) | Echo -> Pin 6 (UNO) / GPIO 18 (ESP32) */
```

### সহজ বাংলায় (In Simple Bangla)
- **IR Obstacle সেন্সর**: সামনে কোনো বাধা থাকলে **`OUT` পিন `LOW` (`0`)** হয়ে যায় (একে *Active-LOW* বলে), আর রাস্তা ফাঁকা থাকলে **`HIGH` (`1`)** থাকে। সেন্সরের ওপরের ছোট স্ক্রু ঘুরিয়ে দূরত্ব অ্যাডজাস্ট করা যায়।
- **Sonar `HC-SR04`**:
  - **`Trig` পিনে `10` মাইক্রোসেকেন্ডের একটি `HIGH` পালস** পাঠালে শব্দ তরঙ্গ বের হয়।
  - **`pulseIn(echoPin, HIGH)`** দিয়ে শব্দ ফিরে আসার সময় (`duration`) মাপা হয়।
  - দূরত্ব বের করার সূত্র: `distance = (duration * 0.034) / 2` (যেহেতু শব্দ গিয়ে আবার ফিরে আসে, তাই `2` দিয়ে ভাগ করতে হয়)। ESP32-তে `HC-SR04`-এর `VCC` অবশ্যই **`VIN`** (`5V`) পিনে দেবে।

---

## Module 4: Analog & Math Sensors (`MQ-2 Gas` Raw ADC + `PPM` Formula)

### 4.1 Analog Input (`analogRead`) vs Digital Input
Digital pins only know `ON` (`HIGH`) or `OFF` (`LOW`). Analog pins measure **how much** voltage is coming in:
- **Arduino UNO**: `10-bit` ADC → **`0 – 1023`** (`0V` to `5V`), pins **`A0–A5`**.
- **ESP32**: `12-bit` ADC → **`0 – 4095`** (`0V` to `3.3V`), use **`ADC1` pins (`32–39`)** like **`GPIO 34`**.
  - *ESP32 Trap*: Never use **`ADC2`** pins (`0, 2, 4, 12–15, 25–27`) for `analogRead()` when **WiFi is ON**!

### 4.2 `MQ-2` Gas Sensor Wiring & Warm-Up
- **Pins**: `VCC` → **`5V`** (UNO) / **`VIN`** (`5V` on ESP32), `GND` → **`GND`**, `A0` → **UNO: `A0`**, **ESP32: `GPIO 34`** *(use a `10kΩ / 20kΩ` voltage divider if `A0` can reach `5V` on ESP32)*.
- **Warm-Up**: `MQ-2` has an internal heater coil. Wait ~`20` seconds (`delay(20000);` in `setup()`) so readings stabilize.

### 4.3 Reading `MQ-2`: Threshold vs Class `PPM` Formula
1. **Simple Threshold (Fast Exam Check)**:
   - Read raw value: `int raw = analogRead(sensorPin);`
   - Trigger alarm when `raw > threshold` (e.g., `> 400` on UNO, `> 1500` on ESP32).
2. **Class `PPM` Calculation (from `mq2_gas_sensor_codes`)**:
   - Constants: `RL = 10`, `m = -0.263`, `b = 0.42`, `Ro = 20`
   - Step 1 (Voltage): `VRL = sensorValue * (5.0 / 1023.0);` *(on ESP32: `3.3 / 4095.0`)*
   - Step 2 (Sensor Resistance): `Rs = ((5.0 * RL) / VRL) - RL;`
   - Step 3 (Ratio & PPM): `ratio = Rs / Ro;` → `ppm = pow(10, ((log10(ratio) - b) / m));`

**Working Code (`MQ-2` Raw ADC + `PPM` → Serial Monitor):**
```cpp
#define MQ2_PIN 34     // Change to A0 for UNO, keep 34 (ADC1) for ESP32
#define ADC_MAX 4095.0 // Change to 1023.0 for UNO, keep 4095.0 for ESP32
#define V_REF   3.3    // Change to 5.0 for UNO, keep 3.3 for ESP32

#define RL 10.0        // Load resistance (kΩ)
#define m -0.263       // Slope from datasheet
#define b 0.42         // Intercept from datasheet
#define Ro 20.0        // Sensor resistance in fresh air

void setup() {
  Serial.begin(9600);
  Serial.println("MQ-2 warming up (20s)...");
  delay(20000);
}

void loop() {
  int raw = analogRead(MQ2_PIN);
  float VRL = raw * (V_REF / ADC_MAX);
  if (VRL < 0.01) VRL = 0.01; // Avoid divide-by-zero
  float Rs = ((5.0 * RL) / VRL) - RL;
  float ratio = Rs / Ro;
  float ppm = pow(10, ((log10(ratio) - b) / m));

  Serial.print("Raw ADC: ");
  Serial.print(raw);
  Serial.print("  |  Gas PPM: ");
  Serial.println(ppm);
  delay(500);
}
/* === PIN INSTRUCTIONS (UNO & ESP32) ===
   MQ-2: VCC -> 5V (UNO) / VIN (ESP32) | GND -> GND | A0 -> A0 (UNO) / GPIO 34 (ESP32) */
```

### সহজ বাংলায় (In Simple Bangla)
- **Analog রিডিং**: `digitalRead` শুধু `0` বা `1` দেয়, কিন্তু `analogRead` ভোল্টেজের পরিমাণ মাপে—**UNO-তে `0–1023`** আর **ESP32-তে `0–4095`**। ESP32-তে সবসময় **`ADC1` পিন (যেমন `34`)** ব্যবহার করবে, কারণ WiFi চালু থাকলে `ADC2` কাজ করে না।
- **`MQ-2` গ্যাস সেন্সর**: ভেতরের হিটার গরম হতে প্রায় **২০ সেকেন্ড** (`delay(20000)`) সময় লাগে। পরীক্ষায় দ্রুত অ্যালার্ম বানাতে `analogRead` এর raw মানের ওপর শর্ত (`if (raw > 400)`) দেওয়া যায়, আর সঠিক **PPM** চাইলে ক্লাসের `VRL → Rs → ratio → pow(10, ...)` সূত্র ব্যবহার করতে হয়।

---

## Module 5: I2C `0.96" OLED` Display + Cross-Board Combined Systems

### 5.1 Hardware I2C Wiring (Strict Pins!)
The `0.96"` OLED uses **I2C** (only 2 data wires: `SDA` for data, `SCL` for clock):
- **Arduino UNO**: **`A4` (`SDA`)**, **`A5` (`SCL`)**, `VCC` → `3.3V`/`5V`, `GND` → `GND`
- **ESP32**: **`GPIO 21` (`SDA`)**, **`GPIO 22` (`SCL`)**, `VCC` → `3V3`, `GND` → `GND`

### 5.2 Libraries & The 4-Step Draw Cycle
Required headers (exact class style):
```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128, 64, &Wire, -1);
```
In `setup()`:
```cpp
if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
  Serial.println(F("SSD1306 allocation failed"));
  for (;;);
}
```
Every time you update the screen in `loop()`, follow these **4 steps**:
1. `display.clearDisplay();` *(erase old frame)*
2. `display.setTextSize(1); display.setTextColor(WHITE);` *(size `1` = small, `2` = big)*
3. `display.setCursor(0, 12); display.println("Hello!");` *(X, Y pixel position)*
4. **`display.display();`** *(pushes buffer to screen—forgetting this leaves the screen blank!)*

### 5.3 Combining Multiple Components (Exam Projects)
When the exam asks for 3–4 components together (e.g., `MQ-2` + `OLED` + `Buzzer` + `LED` or `Sonar` + `OLED` + `Button`):
- Use the **Golden Pin Map** (`pin_cheat_sheet.md`) so zero pins collide.
- Connect all `GND` pins to the breadboard `-` rail and link it to board `GND` (**Common GND**).
- Always print to **`Serial.print()`** too, so you can debug even if the OLED wire is loose.

**Working Code (`0.96" I2C OLED` + Serial Monitor):**
```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(128, 64, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.display();
}

void loop() {
  display.clearDisplay();
  display.setCursor(0, 12);
  display.println("Hello World!");
  display.setCursor(0, 28);
  display.println("CSE 4326 Midterm");
  display.display();

  Serial.println("OLED Updated!");
  delay(1000);
}
/* === PIN INSTRUCTIONS (UNO & ESP32) ===
   OLED: VCC -> 3.3V/5V (UNO) or 3V3 (ESP32) | GND -> GND
         SDA -> A4 (UNO) / GPIO 21 (ESP32) | SCL -> A5 (UNO) / GPIO 22 (ESP32) */
```

### সহজ বাংলায় (In Simple Bangla)
- **OLED ডিসপ্লে (I2C)**: এর পিন ফিক্সড—**UNO-তে `A4` (`SDA`), `A5` (`SCL`)** আর **ESP32-তে `21` (`SDA`), `22` (`SCL`)**।
- **স্ক্রিনে লেখার ৪টি ধাপ**:
  1. `display.clearDisplay();` (আগের লেখা মুছবে)
  2. `display.setTextSize(1);` এবং `display.setTextColor(WHITE);`
  3. `display.setCursor(0, 12);` দিয়ে পজিশন ঠিক করে `display.println(...)`
  4. সবশেষে অবশ্যই **`display.display();`** লিখতে হবে—এটা ভুলে গেলে স্ক্রিন কালো হয়ে থাকবে!

---

## Module 6: *(Safety Bonus)* `DHT11` + ESP32 WiFi & XAMPP

### 6.1 `DHT11` Temperature & Humidity Sensor
- **Pins**: `VCC` → `3.3V`/`5V`, `GND` → `GND`, `DATA` → **UNO: Pin `7`**, **ESP32: `GPIO 4`**.
- **Code**:
  ```cpp
  #include "DHT.h"
  #define DHTPIN 4        // 7 on UNO, 4 on ESP32
  #define DHTTYPE DHT11
  DHT dht(DHTPIN, DHTTYPE);
  ```
  Call `dht.begin();` in `setup()`, then read `float t = dht.readTemperature();` and `float h = dht.readHumidity();` in `loop()` (add `delay(2000);`—`DHT11` is slow and needs ~2s between reads).

**Working Code (`DHT11` → Serial Monitor):**
```cpp
#include "DHT.h"

#define DHTPIN 4       // Change to 7 for Arduino UNO, keep 4 for ESP32
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);  // Set Serial Monitor to 9600 baud
  Serial.println("DHT11 Sensor Starting...");
  dht.begin();
}

void loop() {
  delay(2000); // DHT11 needs ~2 seconds between readings

  float humidity = dht.readHumidity();
  float tempC = dht.readTemperature();      // Celsius
  float tempF = dht.readTemperature(true);  // Fahrenheit (optional)

  if (isnan(humidity) || isnan(tempC)) {
    Serial.println("Failed to read from DHT11! Check wiring.");
    return;
  }

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %  |  Temp: ");
  Serial.print(tempC);
  Serial.print(" C (");
  Serial.print(tempF);
  Serial.println(" F)");
}
/* === PIN INSTRUCTIONS (UNO & ESP32) ===
   DHT11: VCC -> 5V (UNO) / 3V3 (ESP32) | GND -> GND | DATA -> Pin 7 (UNO) / GPIO 4 (ESP32) */
```

### 6.2 ESP32 WiFi + XAMPP Local Server Pipeline
In Week 3, the ESP32 sends sensor data over WiFi to a PHP script on your laptop's **XAMPP** server, which saves it into **MySQL**:
1. **XAMPP Setup**: Start **Apache** and **MySQL** in XAMPP Control Panel → open `http://localhost/phpmyadmin` → create database `sensor_db` and table `dht11` (`Temperature`, `Humidity`).
2. **PHP Receiver (`htdocs/.../insert.php`)**:
   - Connects with `mysqli_connect("localhost", "root", "", "sensor_db")`.
   - Reads `$_POST["temperature"]` and `$_POST["humidity"]` and runs `INSERT INTO dht11 (Temperature, Humidity) VALUES (...)`.
3. **ESP32 Sender (`WiFi.h` + `HTTPClient.h`)**:
   - Connect to **2.4 GHz WiFi** (`WiFi.begin(ssid, password)` — ESP32 does **not** support 5 GHz WiFi!).
   - Find your laptop's IPv4 address using `ipconfig` in Windows Terminal (e.g., `192.168.1.105`).
   - Send HTTP `POST` to `http://192.168.1.105/.../insert.php` with `http.addHeader("Content-Type", "application/x-www-form-urlencoded");` — **never use `localhost` in ESP32 code** (on ESP32, `localhost` means the ESP32 itself, not your PC!).

**Working Code (`ESP32` + `DHT11` → `XAMPP` HTTP POST):**
```cpp
#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "YOUR_2.4GHZ_WIFI";
const char* password = "YOUR_WIFI_PASSWORD";
const char* serverURL = "http://192.168.1.105/sensor/insert.php"; // Use PC IPv4 from ipconfig

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected! IP: " + WiFi.localIP().toString());
}

void loop() {
  delay(5000);
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    Serial.println("DHT11 read failed!");
    return;
  }

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
    String postData = "temperature=" + String(t) + "&humidity=" + String(h);
    int httpCode = http.POST(postData);
    Serial.print("HTTP Response: ");
    Serial.println(httpCode); // 200 = Success!
    http.end();
  }
}
```

### সহজ বাংলায় (In Simple Bangla)
- **`DHT11` সেন্সর**: `DATA` পিন UNO-তে **`7`** আর ESP32-তে **`4`**। `dht.readTemperature()` দিয়ে তাপমাত্রা এবং `dht.readHumidity()` দিয়ে আর্দ্রতা পড়া হয় (প্রতি রিডিংয়ের মাঝে `2` সেকেন্ড `delay(2000)` দেওয়া ভালো)।
- **ESP32 WiFi ও XAMPP**:
  - ESP32 শুধু **2.4 GHz WiFi**-তে যুক্ত হয় (5 GHz-এ হয় না)।
  - XAMPP-এ **Apache ও MySQL** চালু করে `phpmyadmin`-এ `sensor_db` ডাটাবেস বানাতে হয়।
  - ESP32 কোডে সার্ভারের ঠিকানা হিসেবে কখনো `localhost` লেখা যাবে না—কম্পিউটারে `ipconfig` চালিয়ে পাওয়া **IPv4 ঠিকানা** (যেমন `http://192.168.x.x/.../insert.php`) দিতে হবে।
