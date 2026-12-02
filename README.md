# 🚦 Arduino Traffic Light Controller

A beginner-friendly **Arduino Uno R3** traffic light controller simulated and verified in **BenchTwin 3.81.0**, featuring three LEDs (Red, Yellow, Green) with current-limiting resistors, a 12-wire breadboard layout, 3D glTF exports, simulation recordings, and a complete electrical project report.

---

## 📋 Table of Contents

- [Features](#-features)
- [Project Structure](#-project-structure)
- [Repository Contents](#-repository-contents)
- [Hardware & Bill of Materials](#-hardware--bill-of-materials)
- [Circuit Connections & Schematic](#-circuit-connections--schematic)
- [Code (`project.ino`)](#-code-projectino)
- [Timing Sequence](#-timing-sequence)
- [Simulation & Electrical Verification](#-simulation--electrical-verification)
- [Important Wiring Notes (Before Building on Real Hardware)](#-important-wiring-notes-before-building-on-real-hardware)
- [How to Run](#-how-to-run)
- [Powering with a 9V Battery](#-powering-with-a-9v-battery)
- [Troubleshooting](#-troubleshooting)
- [Future Improvements](#-future-improvements)
- [Author](#-author)
- [License](#-license)

---

## ✨ Features

- Automatic, continuous traffic signal cycle (**Green → Yellow → Red**, 12 s per full cycle)
- Configurable phase durations via `delay()` in [`project.ino`](./project.ino)
- Verified safe LED and GPIO pin currents (`11.4 mA` – `12.2 mA` per LED using `220 Ω` resistors)
- Standalone operation support using a 9 V battery (`VIN`/`GND` or DC barrel jack)
- Full digital twin artifacts exported from **BenchTwin** (schematic PDF, 3D `.glb` models, orbit animation, and logic-analyzer simulation video)

---

## 📂 Project Structure

```text
Arduino-Traffic-Light/
├── project.ino                                 # Arduino Uno traffic light sketch (D8, D9, D10)
├── README.md                                   # Project documentation
├── BenchTwin Project 1 – project report.pdf    # BenchTwin schematic, wiring list, BOM & report
├── BenchTwin_Project_1.glb                     # 3D circuit model (glTF 2.0 binary, 65 meshes)
├── benchtwin-project-1.glb                     # Alternate 3D circuit model (glTF 2.0 binary, 67 meshes)
├── BenchTwin_Project_1_spin.webm               # 360° 3D assembly turntable video
└── Screen Recording 2026-12-02 155216.mp4      # Live BenchTwin simulation & Logic Analyzer capture
```

---

## 📁 Repository Contents

| File | Description |
|---|---|
| [`project.ino`](./project.ino) | Arduino C++ sketch controlling pins `D8`, `D9`, and `D10` |
| [`BenchTwin Project 1 – project report.pdf`](./BenchTwin%20Project%201%20%E2%80%93%20project%20report.pdf) | 3-page BenchTwin 3.81.0 report with 3D render, schematic, 12-wire table, BOM, and code |
| [`BenchTwin_Project_1.glb`](./BenchTwin_Project_1.glb) | 3D glTF 2.0 binary model of the circuit assembly (65 meshes) |
| [`benchtwin-project-1.glb`](./benchtwin-project-1.glb) | Alternate 3D glTF 2.0 binary export of the circuit assembly (67 meshes) |
| [`BenchTwin_Project_1_spin.webm`](./BenchTwin_Project_1_spin.webm) | 360° orbit animation of the 3D breadboard and Arduino setup |
| [`Screen Recording 2026-12-02 155216.mp4`](./Screen%20Recording%202026-12-02%20155216.mp4) | BenchTwin live simulation recording with Logic Analyzer waveforms (`D8`–`D10`) |

---

## 🧰 Hardware & Bill of Materials

From the BenchTwin Project 1 report (9 parts, 12 wires):

| Component | Qty | Est. Unit Price | Est. Total |
|---|---|---|---|
| Arduino Uno R3 *(compatible clones ~$10)* | 1 | $27.00 | $27.00 |
| Half-size breadboard (400 pts with extra power bus) | 1 | $3.50 – $5.00 | $8.50 |
| 5 mm LED — Red (`LED 1`) | 1 | $0.10 | $0.10 |
| 5 mm LED — Yellow (`LED 2`) | 1 | $0.10 | $0.10 |
| 5 mm LED — Green (`LED 3`) | 1 | $0.10 | $0.10 |
| ¼ W Resistor, `220 Ω` (`R1`, `R2`, `R3`) | 3 | $0.02 | $0.06 |
| NiMH 9 V rechargeable battery, 200 mAh (`BT1`, optional) | 1 | $6.00 | $6.00 |
| Jumper wires, male-to-male | 1 pack | $4.00 | $4.00 |
| USB-A to USB-B cable (for programming the Uno) | 1 | $3.00 | $3.00 |
| **Estimated Total** | | | **$48.86** |

> **Note:** Prices are typical online single-unit estimates from the BenchTwin report; multi-packs and Uno-compatible boards significantly reduce total cost.

---

## 🔌 Circuit Connections & Schematic

### Recommended Pin Mapping (Matches `project.ino`)

| Signal | Arduino Pin | Resistor | LED | Cathode |
|---|---|---|---|---|
| **Stop (Red)** | `D10` | `220 Ω` | Red LED (`A` → `K`) | `GND` |
| **Ready (Yellow)** | `D9` | `220 Ω` | Yellow LED (`A` → `K`) | `GND` |
| **Go (Green)** | `D8` | `220 Ω` | Green LED (`A` → `K`) | `GND` |

For each LED branch:

```text
Arduino Digital Pin (D8 / D9 / D10) ──► 220 Ω Resistor ──► LED Anode (+ / long leg)
LED Cathode (− / short leg) ──► Shared Breadboard Row (row 11) ──► Arduino GND
```

> ⚠️ **Always use a current-limiting resistor** in series with each LED to prevent over-current damage to both the LED and the ATmega328P GPIO pin.

### BenchTwin Report 12-Wire Netlist (As Exported)

| # | From | To | Notes |
|---|---|---|---|
| 1 | `R3` pin 1 | `LED 1` Anode (`A`, Red) | Series resistor for Red LED |
| 2 | `R1` pin 1 | `LED 2` Anode (`A`, Yellow) | Series resistor for Yellow LED |
| 3 | `R2` pin 1 | `LED 3` Anode (`A`, Green) | Series resistor for Green LED |
| 4 | `LED 3` Cathode (`K`, Green) | `BB1 f11` | Shared ground bus row 11 |
| 5 | `LED 2` Cathode (`K`, Yellow) | `BB1 g11` | Shared ground bus row 11 |
| 6 | `LED 1` Cathode (`K`, Red) | `BB1 h11` | Shared ground bus row 11 |
| 7 | `BB1 i11` | `Uno 1 GND` | Common cathode return to Arduino GND |
| 8 | `R1` pin 2 | `Uno 1 D9` | Yellow LED control |
| 9 | `R3` pin 2 | `Uno 1 D8` | *See [pin swap note](#-important-wiring-notes-before-building-on-real-hardware)* |
| 10 | `R2` pin 2 | `Uno 1 D10` | *See [pin swap note](#-important-wiring-notes-before-building-on-real-hardware)* |
| 11 | `BT1 −` | `Uno 1 VIN` | *See [battery polarity warning](#-important-wiring-notes-before-building-on-real-hardware)* |
| 12 | `BT1 +` | `Uno 1 GND` | *See [battery polarity warning](#-important-wiring-notes-before-building-on-real-hardware)* |

---

## 💻 Code (`project.ino`)

```cpp
int red = 10;
int yellow = 9;
int green = 8;

void setup() {
  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);
}

void loop() {
  digitalWrite(green, HIGH);   // Go
  delay(5000);
  digitalWrite(green, LOW);

  digitalWrite(yellow, HIGH);  // Ready
  delay(2000);
  digitalWrite(yellow, LOW);

  digitalWrite(red, HIGH);     // Stop
  delay(5000);
  digitalWrite(red, LOW);
}
```

---

## ⏱️ Timing Sequence

| Phase | Signal | Pin in `project.ino` | Duration |
|---|---|---|---|
| 1 | Green (Go) | `D8` | `5000 ms` (5 s) |
| 2 | Yellow (Ready) | `D9` | `2000 ms` (2 s) |
| 3 | Red (Stop) | `D10` | `5000 ms` (5 s) |

Adjust the `delay()` arguments inside `loop()` in [`project.ino`](./project.ino) to customize phase durations.

---

## 🔬 Simulation & Electrical Verification

Simulated in **BenchTwin 3.81.0** (`benchtwin.com`) with active **Circuit Checks** and **Logic Analyzer** tracing (`Screen Recording 2026-12-02 155216.mp4`):

- **Circuit Check Status:** `✓ All clear: the circuit checks found nothing to fix.`
- **LED 1 (Red):** `11.4 mA` through `220 Ω` (`220 Ω ≥ 112 Ω min` — safe for LED and GPIO pin)
- **LED 2 (Yellow):** `12.2 mA` through `220 Ω` (`220 Ω ≥ 112 Ω min` — safe for LED and GPIO pin)
- **LED 3 (Green):** `12.2 mA` through `220 Ω` (`220 Ω ≥ 112 Ω min` — safe for LED and GPIO pin)
- **Estimated Total Power Draw:** `~53 mA`
- **Logic Analyzer Channels:** `D8` (5 s pulse) → `D9` (2 s pulse) → `D10` (5 s pulse), repeating cleanly.

---

## ⚠️ Important Wiring Notes (Before Building on Real Hardware)

Two discrepancies were identified when cross-checking [`project.ino`](./project.ino) against the exported BenchTwin PDF schematic/wiring list and screen recording:

1. **Swapped `D8` and `D10` Between Code and BenchTwin Wiring:**
   - [`project.ino`](./project.ino) assigns `red = 10` and `green = 8`, and drives `D8 → D9 → D10`.
   - In the BenchTwin wiring list (wires 9 & 10) and simulation video, `D8` is connected to `R3 → LED 1 (Red)` and `D10` is connected to `R2 → LED 3 (Green)`, which makes the visual sequence run **Red → Yellow → Green** instead of **Green → Yellow → Red**.
   - **Fix:** Either swap the jumper wires on `D8` and `D10` on your breadboard, or update lines 1–3 of [`project.ino`](./project.ino) to `int red = 8;` and `int green = 10;`.

2. **9 V Battery Polarity in the BenchTwin Schematic (`BT1`):**
   - Wires 11 and 12 in the BenchTwin wiring list show `BT1 − → Uno 1 VIN` and `BT1 + → Uno 1 GND`.
   - **Do NOT replicate this polarity on physical hardware.** Unlike the DC barrel jack, the Arduino Uno's `VIN` pin does **not** have a reverse-polarity protection diode and will damage the voltage regulator if wired backward.
   - **Correct physical wiring:** Connect **9 V `+` → `VIN`** and **9 V `−` → `GND`** (or use a DC barrel jack adapter).

---

## 🚀 How to Run

1. Assemble the circuit on a breadboard following the [Recommended Pin Mapping](#recommended-pin-mapping-matches-projectino).
2. Open [`project.ino`](./project.ino) in the **Arduino IDE** (2.x or 1.x).
3. Go to **Tools → Board → Arduino AVR Boards → Arduino Uno**.
4. Select the active serial **Port** under **Tools → Port**.
5. Click **Upload** (`Ctrl + U`) and observe the **Green (5 s) → Yellow (2 s) → Red (5 s)** cycle.

---

## 🔋 Powering with a 9V Battery

Once the sketch is uploaded over USB:

- **Option 1 (Recommended):** Connect a 9 V battery snap with a center-positive **DC barrel jack** to the Arduino Uno barrel connector (includes built-in reverse-polarity diode protection).
- **Option 2:** Connect **Battery `+` → `VIN`** and **Battery `−` → `GND`**.

> Never connect LEDs directly to the 9 V battery, and double-check polarity before powering `VIN`.

---

## 🛠️ Troubleshooting

| Symptom | Likely Cause & Fix |
|---|---|
| An LED does not light up | Verify polarity: long leg (anode) connects to the `220 Ω` resistor; short leg (cathode) goes to `GND`. |
| Lights run Red → Yellow → Green instead of Green → Yellow → Red | `D8` and `D10` wires are swapped relative to [`project.ino`](./project.ino). Swap wires on `D8`/`D10` or swap the pin numbers in code. |
| Only one or two LEDs work | Confirm each LED cathode and resistor lead sit in the intended breadboard rows and that row `11` links cleanly to `Uno GND`. |
| Upload fails in Arduino IDE | Verify **Board: Arduino Uno**, check the COM port, and ensure no serial monitor/simulator is locking the port. |

---

## 🔮 Future Improvements

- [ ] Fix the `D8`/`D10` mapping and `BT1` polarity in the BenchTwin project file and re-export the PDF report
- [ ] Replace blocking `delay()` calls with non-blocking `millis()` state timing
- [ ] Add a pedestrian crossing push button (with hardware/software debouncing) and buzzer alert
- [ ] Expand to a 4-way intersection controller (12 LEDs)

---

## 👨‍💻 Author

**Tejas**  
B.Tech ECE (Minor in CSE), TGPCET  
GitHub: [@tejasbargat16-ux](https://github.com/tejasbargat16-ux)

---

## 📄 License

This project is open source and free to use for educational and learning purposes.
#   A r d u i n o - T r a f f i c - L i g h t  
 