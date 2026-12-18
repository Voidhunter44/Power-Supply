# Project Journal: Programmable Bench Power Supply

## Session 1: December 17, 2026 — Project Planning, KiCad Setup & Full Schematic
**Time Spent:** Started at 12:30 AM - Finished at 6:30 PM

### What I Did
- Set up the repository structure (`/pcb`, `/cad`, `/firmware`, `/images`).
- Defined project specs: **1.0V–20.5V adjustable output** (up to 3A), powered via a **20V USB-C PD** input.
- Installed **KiCad 10** and configured the **impartGUI** plugin (`KICAD_3RD_PARTY` + `EasyEDA` symbol/footprint libraries) to import LCSC components.
- Placed and wired the four main schematic blocks:
  1. **USB-C PD Input:** 16-pin USB-C receptacle (`TYPE-C-31-M-12`) + `CH224K` PD sink controller configured with a `24kΩ` resistor to negotiate 20V.
  2. **5V Logic Rail:** `AP63205WU` step-down buck converter (`20V -> 5V`) feeding the Raspberry Pi Pico's `VSYS` pin through an `SS14` Schottky protection diode.
  3. **Control & UI:** Raspberry Pi Pico (`RP2040`), `4.7kΩ` I2C pull-up resistors, 4-pin header for a `1.3" OLED`, `EC11` rotary encoder with push switch, and an output enable toggle switch.
  4. **Programmable Buck-Boost & Sensing:** `MP8859GQ-0000-Z` I2C buck-boost converter + `INA226AIDGSR` voltage/current monitor with a `10mΩ` shunt resistor and `SS34` output flyback diode.

### Challenges & Decisions
- **Switched MCU to Raspberry Pi Pico:** Chose a Raspberry Pi Pico module instead of a  RP2040 QFN chip to make hand-soldering much easier and avoid external crystal/flash routing.
- **Switched Buck-Boost IC (`TPS55288` -> `MP8859GQ-0000-Z`):** Realized the `TPS55288` required external high-side/low-side MOSFETs, so I swapped to the `MP8859GQ-0000-Z` which combines all four power MOSFETs internally and adjusts from 1.0V to 20.47V in 10mV steps over I2C.
- **Added Reverse-Power Protection:** Placed an `SS14` Schottky diode between the 5V buck output and Pico `VSYS` so plugging a USB cable into the Pico for programming won't back-feed power into the regulator.

### Next Steps
- Finish connecting the output shunt (`R5`) and `INA226` sense lines in Block 4, add No-Connect flags to unused Pico pins, and pass KiCad's Electrical Rules Checker (ERC).
- Assign PCB footprints and begin manual trace routing on a 4-layer PCB.

---

## Session 2: December 17, 2026 — 
**Time Spent:** Started at 8:45 AM 

### What I Did


### Challenges & Decisions

### Next Steps
