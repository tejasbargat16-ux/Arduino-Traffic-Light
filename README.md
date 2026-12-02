# 🚦 Arduino Traffic Light Controller

A beginner-friendly **Arduino Uno R3** traffic light controller, simulated and verified in **BenchTwin 3.81.0**. It uses three LEDs (Red, Yellow, Green) with current-limiting resistors on a breadboard, and includes 3D glTF exports, simulation recordings and a complete electrical project report.

---

## Table of Contents

- [Features](#features)
- [Repository Contents](#repository-contents)
- [Hardware & Bill of Materials](#hardware--bill-of-materials)
- [Circuit Connections](#circuit-connections)
- [Code](#code)
- [Timing Sequence](#timing-sequence)
- [Simulation & Electrical Verification](#simulation--electrical-verification)
- [Known Issues in the BenchTwin Export](#known-issues-in-the-benchtwin-export)
- [How to Run](#how-to-run)
- [Powering with a 9V Battery](#powering-with-a-9v-battery)
- [Troubleshooting](#troubleshooting)
- [Future Improvements](#future-improvements)
- [Author](#author)
- [License](#license)

---

## Features

- Automatic, continuous cycle: **Green → Yellow → Red** (12 s per full cycle)
- Phase durations configurable via `delay()` in [`project.ino`](./project.ino)
- Safe LED and GPIO currents (`11.4 mA` – `12.2 mA` per LED with `220 Ω` resistors)
- Standalone operation on a 9V battery (`VIN`/`GND` or DC barrel jack)
- Digital twin artifacts from **BenchTwin**: schematic PDF, 3D `.glb` models, orbit animation and logic analyzer recording

---

## Repository Contents

```text
Arduino-Traffic-Light/
├── project.ino
├── README.md
├── BenchTwin Project 1 – project report.pdf
├── BenchTwin_Project_1.glb
├── benchtwin-project-1.glb
├── BenchTwin_Project_1_spin.webm
└── Screen Recording 2026-12-02 155216.mp4
```

| File | Description |
|---|---|
| [`project.ino`](./project.ino) | Arduino sketch controlling pins `D8`, `D9` and `D10` |
| [`BenchTwin Project 1 – project report.pdf`](./BenchTwin%20Project%201%20%E2%80%93%20project%20report.pdf) | 3-page report: 3D render, schematic, 12-wire table, BOM and code |
| [`BenchTwin_Project_1.glb`](./BenchTwin_Project_1.glb) | 3D glTF 2.0 model of the circuit (65 meshes) |
| [`benchtwin-project-1.glb`](./benchtwin-project-1.glb) | Alternate 3D glTF 2.0 export (67 meshes) |
| [`BenchTwin_Project_1_spin.webm`](./BenchTwin_Project_1_spin.webm) | 360° orbit animation of the breadboard and Arduino |
| [`Screen Recording 2026-12-02 155216.mp4`](./Screen%20Recording%202026-12-02%20155216.mp4) | Live simulation with Logic Analyzer waveforms (`D8`–`D10`) |

---

## Hardware & Bill of Materials

From the BenchTwin Project 1 report (9 parts, 12 wires):

| Component | Qty | Est. Unit Price | Est. Total |
|---|---|---|---|
| Arduino Uno R3 *(compatible clones ~$10)* | 1 | $27.00 | $27.00 |
| Half-size breadboard (400 pts, extra power bus) | 1 | $3.50 – $5.00 | $8.50 |
| 5 mm LED, Red (`LED 1`) | 1 | $0.10 | $0.10 |
| 5 mm LED, Yellow (`LED 2`) | 1 | $0.10 | $0.10 |
| 5 mm LED, Green (`LED 3`) | 1 | $0.10 | $0.10 |
| ¼ W resistor, `220 Ω` (`R1`, `R2`, `R3`) | 3 | $0.02 | $0.06 |
| NiMH 9V rechargeable battery, 200 mAh (`BT1`, optional) | 1 | $6.00 | $6.00 |
| Jumper wires, male-to-male | 1 pack | $4.00 | $4.00 |
| USB-A to USB-B cable (to program the Uno) | 1 | $3.00 | $3.00 |
| **Estimated Total** | | | **$48.86** |

> Prices are typical single-unit online estimates from the BenchTwin report. Multi-packs and Uno-compatible boards reduce the total significantly.

---

## Circuit Connections

### Pin Mapping (matches `project.ino`)

| Signal | Arduino Pin | Resistor | LED | Cathode |
|---|---|---|---|---|
| **Stop (Red)** | `D10` | `220 Ω` | Red LED | `GND` |
| **Ready (Yellow)** | `D9` | `220 Ω` | Yellow LED | `GND` |
| **Go (Green)** | `D8` | `220 Ω` | Green LED | `GND` |

For each LED branch:

```text
Arduino Pin (D8 / D9 / D10) ──► 220 Ω Resistor ──► LED Anode (+, long leg)
LED Cathode (−, short leg)  ──► Shared breadboard row 11 ──► Arduino GND
```

> ⚠️ Always use a current-limiting resistor in series with each LED to protect both the LED and the ATmega328P GPIO pin.

### BenchTwin 12-Wire Netlist (as exported)

| # | From | To | Notes |
|---|---|---|---|
| 1 | `R3` pin 1 | `LED 1` Anode (Red) | Series resistor for Red |
| 2 | `R1` pin 1 | `LED 2` Anode (Yellow) | Series resistor for Yellow |
| 3 | `R2` pin 1 | `LED 3` Anode (Green) | Series resistor for Green |
| 4 | `LED 3` Cathode | `BB1 f11` | Shared ground row 11 |
| 5 | `LED 2` Cathode | `BB1 g11` | Shared ground row 11 |
| 6 | `LED 1` Cathode | `BB1 h11` | Shared ground row 11 |
| 7 | `BB1 i11` | `Uno 1 GND` | Common cathode return |
| 8 | `R1` pin 2 | `Uno 1 D9` | Yellow control |
| 9 | `R3` pin 2 | `Uno 1 D8` | ⚠️ Differs from code, see [Known Issues](#known-issues-in-the-benchtwin-export) |
| 10 | `R2` pin 2 | `Uno 1 D10` | ⚠️ Differs from code, see [Known Issues](#known-issues-in-the-benchtwin-export) |
| 11 | `BT1 −` | `Uno 1 VIN` | ⚠️ Reversed polarity, see [Known Issues](#known-issues-in-the-benchtwin-export) |
| 12 | `BT1 +` | `Uno 1 GND` | ⚠️ Reversed polarity, see [Known Issues](#known-issues-in-the-benchtwin-export) |

---

## Code

[`project.ino`](./project.ino):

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

## Timing Sequence

| Phase | Signal | Pin | Duration |
|---|---|---|---|
| 1 | Green (Go) | `D8` | `5000 ms` (5 s) |
| 2 | Yellow (Ready) | `D9` | `2000 ms` (2 s) |
| 3 | Red (Stop) | `D10` | `5000 ms` (5 s) |

Change the `delay()` values inside `loop()` to customize the phase durations.

---

## Simulation & Electrical Verification

Simulated in **BenchTwin 3.81.0** with **Circuit Checks** and **Logic Analyzer** tracing (`Screen Recording 2026-12-02 155216.mp4`):

- **Circuit Check:** ✓ All clear, nothing to fix
- **LED 1 (Red):** `11.4 mA` through `220 Ω` (min safe `112 Ω`)
- **LED 2 (Yellow):** `12.2 mA` through `220 Ω` (min safe `112 Ω`)
- **LED 3 (Green):** `12.2 mA` through `220 Ω` (min safe `112 Ω`)
- **Estimated total draw:** `~53 mA`
- **Logic Analyzer:** `D8` (5 s) → `D9` (2 s) → `D10` (5 s), repeating cleanly

---

## Known Issues in the BenchTwin Export

Cross-checking `project.ino` against the BenchTwin PDF, wiring list and recording shows two discrepancies. **The code and the Pin Mapping table above are correct; the BenchTwin file needs fixing.**

### 1. `D8` and `D10` swapped in the BenchTwin wiring

- The code uses `red = 10` and `green = 8`.
- In BenchTwin wires 9 and 10, `D8` drives the Red LED and `D10` drives the Green LED, so the simulation runs **Red → Yellow → Green** instead of **Green → Yellow → Red**.
- **Fix:** swap the jumper wires on `D8` and `D10`, or change lines 1–3 of `project.ino` to `int red = 8;` and `int green = 10;`.

### 2. 9V battery polarity (`BT1`)

- Wires 11 and 12 show `BT1 − → VIN` and `BT1 + → GND`.
- **Do not copy this on real hardware.** The `VIN` pin has no reverse-polarity protection, so reversed wiring can damage the voltage regulator.
- **Correct wiring:** `9V +` → `VIN` and `9V −` → `GND`, or use the DC barrel jack.

---

## How to Run

1. Build the circuit using the [Pin Mapping](#pin-mapping-matches-projectino).
2. Open [`project.ino`](./project.ino) in the **Arduino IDE** (1.x or 2.x).
3. Select **Tools → Board → Arduino AVR Boards → Arduino Uno**.
4. Select the correct **Port** under **Tools → Port**.
5. Click **Upload** (`Ctrl + U`).
6. Watch the **Green (5 s) → Yellow (2 s) → Red (5 s)** cycle.

---

## Powering with a 9V Battery

After uploading the sketch over USB:

- **Option 1 (recommended):** plug a 9V battery snap with a center-positive **DC barrel jack** into the Uno (has built-in reverse-polarity protection).
- **Option 2:** Battery `+` → `VIN`, Battery `−` → `GND`.

> Never connect LEDs directly to the 9V battery, and double-check polarity before powering `VIN`.

---

## Troubleshooting

| Symptom | Likely Cause & Fix |
|---|---|
| An LED does not light up | Check polarity: long leg (anode) to the `220 Ω` resistor, short leg (cathode) to `GND`. |
| Sequence runs Red → Yellow → Green | `D8` and `D10` wires are swapped relative to the code. Swap the wires or the pin numbers. |
| Only one or two LEDs work | Check that each LED and resistor share the intended breadboard row and that row `11` connects to `Uno GND`. |
| Upload fails | Check **Board: Arduino Uno**, the COM port, and that no serial monitor or simulator is holding the port. |

---

## Future Improvements

- [ ] Fix the `D8`/`D10` mapping and `BT1` polarity in the BenchTwin project and re-export the PDF
- [ ] Replace blocking `delay()` with non-blocking `millis()` timing
- [ ] Add a pedestrian push button (with debouncing) and buzzer alert
- [ ] Expand to a 4-way intersection controller (12 LEDs)

---

## Author

**Tejas**
B.Tech ECE (Minor in CSE), TGPCET
GitHub: [@tejasbargat16-ux](https://github.com/tejasbargat16-ux)

---

## License

This project is open source and free to use for educational and learning purposes.
