## Bill of Materials (BOM)

**Architecture:** Raspberry Pi Pico + CH224K USB-C PD + MP8859 Buck-Boost + INA226 Power Monitor  
**Output Range:** 1.0V – 20.47V (up to 3A) via 20V USB-C PD Input  
**Estimated Total:** ~$55 – $70 USD  

| Subsystem | Part / Component | Specific Model / Value | LCSC / Ref | Qty | Est. Cost | Suggested Vendor |
| :--- | :--- | :--- | :--- | :---: | :---: | :--- |
| **USB-C PD Input** | USB-C Receptacle (16-pin) | `TYPE-C-31-M-12` (5A rated) | `C2765186` | 1 | $0.50 | LCSC |
| **USB-C PD Input** | USB-C PD Sink Controller | `CH224K` (SOP-10) | `C970725` | 1 | $0.45 | LCSC |
| **USB-C PD Input** | PD Resistors & Decoupling Caps | `1kΩ`, `24kΩ` (0805) + `1µF`, `100nF`, `10µF` | `R1–R2, C1–C3` | 1 set | $0.50 | LCSC |
| **5V Logic Power** | 20V-to-5V Buck Converter IC | `AP63205WU-7` (SOT-23-6) | `C2071771` | 1 | $0.80 | LCSC |
| **5V Logic Power** | 5V Buck Inductor & Capacitors | `4.7µH` Inductor + `10µF` (35V), `100nF`, `22µF` (x2) | `L1, C4–C7` | 1 set | $0.90 | LCSC |
| **5V Logic Power** | Pico `VSYS` Protection Diode | `SS14` Schottky Diode (SMA) | `D1` | 1 | $0.20 | LCSC |
| **Buck-Boost Stage** | Programmable Buck-Boost IC | `MP8859GQ-0000-Z` (I2C, QFN-16) | `C5439043` | 1 | $3.20 | LCSC |
| **Buck-Boost Stage** | Main Power Inductor | `4.7µH` Shielded Inductor (≥ 6A–8A) | `L2` | 1 | $1.50 | LCSC |
| **Buck-Boost Stage** | Buck-Boost Input/Output Caps | `22µF` 35V (x4), `1µF` (x1), `100nF` (x5) | `C8–C15` | 1 set | $1.80 | LCSC |
| **Buck-Boost Stage** | Output Flyback Diode | `SS34` (40V 3A Schottky Diode, SMA/SMB) | `D2` | 1 | $0.25 | LCSC |
| **Current Sensor** | Digital Power Monitor IC | `INA226AIDGSR` (VSSOP-10) | `C49851` | 1 | $1.80 | LCSC |
| **Current Sensor** | Current Shunt & Bypass Cap | `10mΩ` (0.01Ω) 1% 2W (2512) + `100nF` | `R5, C16` | 1 set | $0.45 | LCSC |
| **Microcontroller** | Main MCU Board | `Raspberry Pi Pico` (RP2040) | `A1` | 1 | $4.00 | DigiKey / Amazon |
| **User Interface** | I2C Pull-Up Resistors | `4.7kΩ` Resistors (0805) | `R3, R4` | 2 | $0.10 | LCSC |
| **User Interface** | OLED Display | `1.3" OLED` I2C Module (SH1106 / SSD1306, 4-pin) | `J1` | 1 | $3.50 | AliExpress / Amazon |
| **User Interface** | Rotary Encoder + Knob | `EC11` Rotary Encoder with Push Switch | `SW1` | 1 | $1.50 | AliExpress / LCSC |
| **User Interface** | Output Enable Switch | SPDT Panel Toggle Switch | `J3` | 1 | $1.00 | LCSC / AliExpress |
| **Output & Case** | Banana Plug Binding Posts | 4mm Panel-Mount Binding Posts (Red & Black) | `J2` | 2 | $2.50 | Amazon / AliExpress |
| **Output & Case** | Case Hardware & Wire | M3 Heat-Set Inserts, M3 Screws, 16AWG Silicone Wire | — | 1 set | $5.00 | Amazon / AliExpress |
| **Manufacturing** | Custom 4-Layer PCB + Stencil | 4-Layer PCB (< 100×100mm) + Frameless Stencil | — | 1 set | $14–$17 | JLCPCB |
| **Assembly Aids** | Solder Paste + Mini Hot Plate | Low-temp Sn42/Bi58 Solder Paste + USB-C Hot Plate | — | 1 set | $18.00 | Amazon / AliExpress |
| **Optional Power** | USB-C PD Wall Charger | 65W or 100W GaN USB-C Charger + 5A Cable | — | 1 | $18.00 | Amazon |
