# Programmable Bench Power Supply

This is a small bench power supply for testing circuits. It runs from a USB-C charger. I can set the voltage and the current limit with one knob, and the screen shows what the circuit is actually getting.

I wanted to learn making schematic and my own PCB in KiCAD. I also wanted to get better at wiring and soldering real parts, and write code.

![Power supply enclosure with the board inside](images/cad/filled%20enclosure.png)

[Rev 1 PCB layout](images/Draft%202/PCB.png) · [Schematic](images/Draft%202/Schematic.png) · [Enclosure with the lid off](images/cad/enclosure%20without%20top.png) · [Build journal](JOURNAL.md)

## Key Specs

- **Input:** A USB-C PD charger and cable that support 15 V at 3 A.
- **Output:** 1.00 to 20.00 V setpoint. The current limit changes in 50 mA steps, and the code lowers the max current setting at higher voltages.
- **Controls:** Turn the knob to change the setting. Press it to switch between voltage and current limit. The front switch turns the output posts on or off.
- **Board:** 85 × 65 mm, four copper layers, with four M3 mounting holes.
- **Status:** The board and enclosure are designed, and I checked the full code in an emulator. The assembled board still needs testing, specifically I still need to test it at low voltage and current and in actual load.

## Architecture

The `CH224K` asks the USB-C charger for 15 V. The eFuse in it limits current before power goes to `MP8859`, which steps the voltage up or down.

The Raspberry Pi Pico sets the voltage and current limit. The `INA226` reads the voltage at the posts and measures current. The OLED shows those readings next to the settings. I used two inner layers on the board so ground has a layer to itself and the power lines have room.

The posts are behind a relay that's open by default. The Pico has to check the settings and show the output, and the front switch has to be on. After startup, I have to turn the switch off and back on before the posts can turn on again.

## How to Build It

### Firmware

1. In the Arduino IDE, add the [Arduino-Pico board package](https://arduino-pico.readthedocs.io/en/latest/install.html) by Earle Philhower. Select **Raspberry Pi Pico** as the board.
2. Install **U8g2** from Library Manager for the full code with the OLED.
3. Put [PA1.ino](/firmware/PA1.ino) in a folder named `PA1`. Open it in the app and click **Verify** to compile. Plug the Pico in and upload it. 

### Board and Enclosure

1. Open [the Rev 1 project](pcb/Power-Supply/Revision%201/Power-Supply.kicad_pro) in KiCad. Use the complete project with its custom libraries if KiCad reports missing parts.
2. Open the [STEP assembly](cad/step%20files/Power-Supply%20Enclosure.step) to see how things fit. Print the small OLED window gauge before the full cover to make sure everything works.
3. On first time start, leave the posts without anything and start with the switch off. Check that the display and knob work, then turn on the switch and measure it with a multimeter. Test with small load then higher load.

## Off-Board Parts Wiring Instruction Table

| PCB connector | Pin / terminal | Wire color / gauge | Off-board component | Destination pin |
| --- | --- | --- | --- | --- |
| J1 (OLED header) | 1 · GND | Adafruit #266 jumper; any color | HiLetgo SSD1309 OLED | 1 · GND |
| J1 (OLED header) | 2 · 3.3 V | Adafruit #266 jumper; any color | HiLetgo SSD1309 OLED | 2 · VDD |
| J1 (OLED header) | 3 · SCL | Adafruit #266 jumper; any color | HiLetgo SSD1309 OLED | 3 · SCL |
| J1 (OLED header) | 4 · SDA | Adafruit #266 jumper; any color | HiLetgo SSD1309 OLED | 4 · SDA |
| J3 (enable header) | 1 · GND | Adafruit #1003 pigtail, 24 AWG | C&K 7101SYZBE toggle | Lug 2 · COM |
| J3 (enable header) | 2 · Enable signal | Adafruit #1003 pigtail, 24 AWG | C&K 7101SYZBE toggle | Lug 1 · Throw; leave lug 3 unused |
| J2 (output screw terminal) | 1 · OUT+ | Red suggested; wire rated for the load | Red Pomona 3760-2 binding post | Rear solder turret · positive |
| J2 (output screw terminal) | 2 · GND | Black suggested; wire rated for the load | Black Pomona 3760-0 binding post | Rear solder turret · return |
| USB1 (USB-C input) | USB-C receptacle | No internal wiring | USB-C PD charger | Plug the cable into USB1 |
| SW1 (encoder) | Encoder shaft | No wiring | Adafruit #5527 knob | Fit onto the shaft and tighten the set screw |



# Bill of Materials (BOM)

**Architecture:** Rev 1: Raspberry Pi Pico + CH224K USB-C PD sink + TPS259470L input eFuse + MP8859 buck-boost + INA226 power monitor + relay-switched output.

**Output range:** 1.00-20.00 V setpoint; 15 V / 3 A USB-C PD input required. Estimated firmware current-limit caps: 2.65 A at 12 V, 2.10 A at 15 V, 1.60 A at 20 V.
**Estimated total:** **$577.74 USD**.

| Subsystem | Part / Component | Specific Model / Value | LCSC / Ref | Qty | Est. Cost | Suggested Vendor |
| --- | --- | --- | --- | ---: | ---: | --- |
| USB-C PD input | USB-C PD receptacle | GCT `USB4105-GF-A`; 48 V DC, 5 A total on VBUS | USB1 / `C3020560` | 1 | incl. in PCBWay order | PCBWay |
| USB-C PD input | USB-C PD sink controller | WCH `CH224K`; ESSOP-10 with exposed ground pad | U1 / `C970725` | 1 | incl. in PCBWay order | PCBWay |
| USB-C PD input | CH224K VDD feed resistor | Panasonic `ERJ-P08F1001V`; 1 kΩ, ±1%, 0.66 W, 1206 | R1 / `C4261071` | 1 | incl. in PCBWay order | PCBWay |
| USB-C PD input | 15 V PD request resistor | Yageo `RC0603FR-0756KL`; 56 kΩ, ±1%, 0603 | R2 | 1 | incl. in PCBWay order | PCBWay |
| USB-C PD input | VBUS sense resistor | Yageo `RC0603FR-0710KL`; 10 kΩ, 0603 | R6 | 1 | incl. in PCBWay order | PCBWay |
| USB-C PD input | Raw input capacitor | TDK `C3225X7R1H475K250AB`; 4.7 µF, 50 V X7R, 1210 | C1 | 1 | incl. in PCBWay order | PCBWay |
| USB-C PD input | Raw input bypass | TDK `C1608X7R1H104K080AA`; 100 nF, 50 V X7R, 0603 | C2, C25 / `C72453` | 2 | incl. in PCBWay order | PCBWay |
| USB-C PD input | PD controller VDD bypass | TDK `C2012X7R1H105K125AB`; 1 µF, 50 V X7R, 0805 | C3 / `C3867006` | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | Latching input eFuse | TI `TPS259470LRPWR`; RPW VQFN-HR-10 | U5 / `C3662793` | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | Standby 3.3 V regulator | TI `TPS70933DBVR`; SOT-23-5 | U6 / `C89347` | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | PD/UV qualification logic | TI `SN74LVC1G57DBVR`; SOT-23-6 | U7 / `C485080` | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | UV comparator and reference | TI `TLV3011BIDBVR`; SOT-23-6; open-drain output | U8 / `C20345920` | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | PD and UV pull-ups | Yageo `RC0603FR-0710KL`; 10 kΩ, 0603 | R7, R10 | 2 | incl. in PCBWay order | PCBWay |
| Input protection and startup | UV divider upper resistor | Yageo `RT0603BRD0797K6L`; 97.6 kΩ, ±0.1%, 0603 | R8 / `C861608` | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | UV and OV divider lower resistors | Yageo `RT0603BRD0710KL`; 10 kΩ, ±0.1%, 0603 | R9, R13 / `C95204` | 2 | incl. in PCBWay order | PCBWay |
| Input protection and startup | eFuse enable pull-down | Yageo `RC0603FR-07100KL`; 100 kΩ, 0603 | R11 | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | OV divider upper resistor | Panasonic `ERA-3AEB1273V`; 127 kΩ, ±0.1%, 0603 | R12 | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | Input current-limit resistor | Yageo `RC0603FR-131K3L`; 1.30 kΩ, ±1%, 0603 | R14 | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | Stage-enable pull-up | Yageo `RC0603FR-0715KL`; 15 kΩ, 0603 | R15 | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | Standby regulator input cap | TDK `C2012X7R1H105K125AB`; 1 µF, 50 V X7R, 0805 | C17 / `C3867006` | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | Standby regulator output cap | TDK `C2012X7R1E475K125AB`; 4.7 µF, 25 V X7R, 0805 | C18 | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | Standby logic decoupling | TDK `C1608X7R1H104K080AA`; 100 nF, 0603 | C19, C20 / `C72453` | 2 | incl. in PCBWay order | PCBWay |
| Input protection and startup | eFuse slew-rate capacitor | Samsung `CL10B472KB8NNNC`; 4.7 nF, 50 V X7R, 0603 | C21 / `C1621` | 1 | incl. in PCBWay order | PCBWay |
| Input protection and startup | Protected VIN bulk capacitor | Panasonic `EEU-FR1V101`; 100 µF, 35 V, radial Ø8 mm / 3.50 mm pitch | C29 | 1 | incl. in PCBWay order | PCBWay |
| 5 V logic power | Auxiliary 5 V buck converter | Diodes Inc. `AP63205WU-7`; TSOT-23-6 | U2 / `C2071056` | 1 | incl. in PCBWay order | PCBWay |
| 5 V logic power | Auxiliary buck inductor | Coilcraft `XAL7030-472MEC`; 4.7 µH shielded | L1 / `C19191671` | 1 | incl. in PCBWay order | PCBWay |
| 5 V logic power | Auxiliary buck input capacitor | TDK `C3225X7R1H106K250AC`; 10 µF, 50 V X7R, 1210 | C4 / `C2181731` | 1 | incl. in PCBWay order | PCBWay |
| 5 V logic power | Auxiliary bootstrap capacitor | TDK `C1608X7R1H104K080AA`; 100 nF, 50 V X7R, 0603 | C5 / `C72453` | 1 | incl. in PCBWay order | PCBWay |
| 5 V logic power | Auxiliary output capacitors | TDK `C3225X7R1H226M250AC`; 22 µF, 50 V X7R, 1210 | C6, C7 / `C56283271` | 2 | incl. in PCBWay order | PCBWay |
| 5 V logic power | Pico VSYS isolation diode | Vishay `SS14-E3/61T`; 40 V / 1 A Schottky, SMA | D1 / `C47460` | 1 | incl. in PCBWay order | PCBWay |
| Buck-boost stage | Programmable buck-boost converter | MPS `MP8859GQ-0000-Z`; MPS QFN-16, 3 × 3 mm | U3 / `C5439043` | 1 | incl. in PCBWay order | PCBWay |
| Buck-boost stage | Main power inductor | Coilcraft `XAL7030-472MEC`; 4.7 µH shielded | L2 / `C19191671` | 1 | incl. in PCBWay order | PCBWay |
| Buck-boost stage | Buck-boost input ceramic | TDK `C3225X7R1H226M250AC`; 22 µF, 50 V X7R, 1210 | C8 / `C56283271` | 1 | incl. in PCBWay order | PCBWay |
| Buck-boost stage | Input/output high-frequency and bootstrap caps | TDK `C1608X7R1H104K080AA`; 100 nF, 50 V X7R, 0603 | C9, C11, C12, C15 / `C72453` | 4 | incl. in PCBWay order | PCBWay |
| Buck-boost stage | Converter VCC bypass | TDK `C2012X7R1H105K125AB`; 1 µF, 50 V X7R, 0805 | C10 / `C3867006` | 1 | incl. in PCBWay order | PCBWay |
| Buck-boost stage | Converter output ceramics | TDK `C3225X7R1H106K250AC`; 10 µF, 50 V X7R, 1210 | C13, C14 / `C2181731` | 2 | incl. in PCBWay order | PCBWay |
| Buck-boost stage | Converter output bulk cap | Panasonic `EEU-FR1V101`; 100 µF, 35 V, radial Ø8 mm / 3.50 mm pitch | C26 | 1 | incl. in PCBWay order | PCBWay |
| Buck-boost stage | Converter OC set resistor | Yageo `RC0603FR-0721K5L`; 21.5 kΩ, 0603 | R16 | 1 | incl. in PCBWay order | PCBWay |
| Buck-boost stage | Converter OC filter capacitor | Samsung `CL10B223KB8NNNC`; 22 nF, 50 V X7R, 0603 | C22 / `C21122` | 1 | incl. in PCBWay order | PCBWay |
| Current and voltage sensing | Digital current/voltage monitor | TI `INA226AIDGSR`; DGS VSSOP-10 | U4 / `C49851` | 1 | incl. in PCBWay order | PCBWay |
| Current and voltage sensing | Kelvin shunt resistor | Vishay `WSLP2512R0100FEA`; 10 mΩ, ±1%, 2512 | R5 / `C241862` | 1 | incl. in PCBWay order | PCBWay |
| Current and voltage sensing | INA226 bypass capacitor | TDK `C1608X7R1H104K080AA`; 100 nF X7R, ≥16 V, 0603 | C16 / `C72453` | 1 | incl. in PCBWay order | PCBWay |
| Microcontroller and UI | Raspberry Pi Pico (RP2040) | Raspberry Pi `SC0915`; SC0915 | A1 | 1 | incl. in PCBWay order | PCBWay |
| Microcontroller and UI | I²C pull-up resistors | Yageo `RC0603FR-074K7L`; 4.7 kΩ, ±1%, 0603 | R3, R4 / `C99782` | 2 | incl. in PCBWay order | PCBWay |
| Microcontroller and UI | PCB I²C/display header | Samtec `TSW-104-07-G-S`; 1×4, 2.54 mm, vertical | J1 | 1 | incl. in PCBWay order | PCBWay |
| Microcontroller and UI | Rotary encoder with push switch | Alps Alpine `EC11E15244G1`; Vertical 20 mm shaft, mechanical candidate | SW1 / `C370970` | 1 | incl. in PCBWay order | PCBWay |
| Microcontroller and UI | PCB output-enable switch header | Samtec `TSW-102-07-G-S`; 1×2, 2.54 mm, vertical | J3 | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Normally-open output disconnect | Omron `G5LE-1 DC5`; 5 V coil, SPDT relay; use NO contacts | K1 / `C152704` | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Relay coil driver | AOS `AO3400A`; N-channel MOSFET, SOT-23 | Q1 / `C20917` | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Relay coil flyback diode | Vishay `SS14-E3/61T`; 40 V / 1 A Schottky, SMA | D3 / `C47460` | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Output switch Schmitt inverter | TI `SN74LVC1G14DBVR`; SOT-23-5 | U9 / `C7835` | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Relay enable 3-input AND | TI `SN74LVC1G11DBVR`; SOT-23-6 | U10 / `C22046` | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Output arm D flip-flop | TI `SN74LVC1G175DBVR`; SOT-23-6 | U11 / `C128412` | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | ALT / AUX Schmitt buffers | TI `SN74LVC1G17DBVR`; SOT-23-5 | U12, U15 / `C7836` | 2 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Arm clear AND gate | TI `SN74LVC1G08DBVR`; SOT-23-5 | U13 | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | AUX-good comparator and reference | TI `TLV3012BIDBVR`; SOT-23-6 | U14 / `C20345924` | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Logic bias and AUX divider bottom | Yageo `RC0603FR-0710KL`; 10 kΩ, 0603 | R17, R18, R19, R24 | 4 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Relay gate series resistor | Yageo `RC0603FR-07100RL`; 100 Ω, 0603 | R20 | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Relay gate pull-down | Yageo `RC0603FR-07100KL`; 100 kΩ, 0603 | R21 | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | AUX-good divider upper resistor | Yageo `RC0603FR-0726K1L`; 26.1 kΩ, 0603 | R23 | 1 | incl. in PCBWay order | PCBWay |
| Output interlock and relay | Relay interlock/logic decoupling | TDK `C1608X7R1H104K080AA`; 100 nF, 0603 | C23, C24, C30, C31, C32, C33, C34 / `C72453` | 7 | incl. in PCBWay order | PCBWay |
| Output terminals | PCB output screw terminal | Phoenix Contact `1715721`; 5.08 mm two-position Phoenix terminal | J2 / `C480516` | 1 | incl. in PCBWay order | PCBWay |
| Output terminals | Output negative-transient clamp diode | Vishay `SS34-E3/57T`; 40 V / 3 A Schottky, SMC | D2 / `C13354` | 1 | incl. in PCBWay order | PCBWay |
| Output terminals | Post-output bleeder | Yageo `RC0603FR-0710KL`; 10 kΩ, 0603 | R22 | 1 | incl. in PCBWay order | PCBWay |

## Off-board hardware, order costs and printing

| Subsystem | Part / Component | Specific Model / Value | LCSC / Ref | Qty | Est. Cost | Suggested Vendor |
| --- | --- | --- | --- | ---: | ---: | --- |
| UI | 2.42-inch green OLED + header and leads | HiLetgo SSD1309, 128×64, native 4-pin I²C (GND / VDD / SCL / SDA), 3.3 V; Samtec TSW-104-07-G-S 2.54 mm male header for the OLED end of the cable (separate from the PCB-mounted J1 header) and Adafruit #266 female–female leads | Mates with J1 | 1 display + 1 header + 1 lead pack | $21.91 | [Xpart](https://xpart.org/product/hiletgo-2-42-ssd1309-128x64-color-green-oled-display-module-2-42-inch-oled-lcd-display-module-iic-i2c-4-pin/) + [DigiKey header](https://www.digikey.com/en/products/detail/samtec-inc/TSW-104-07-G-S/1101323) + [DigiKey leads](https://www.digikey.com/en/products/detail/adafruit-industries-llc/266/5629427) |
| UI | Output-enable panel switch and harness | C&K 7101SYZBE maintained toggle; Adafruit #1003 2.54 mm two-pin pigtail | J3 | 1 switch + 1 pack of 4 | $14.29 | [DigiKey](https://www.digikey.com/en/products/detail/littelfuse-c-k/7101SYZBE/13113) + [Adafruit](https://www.adafruit.com/product/1003) |
| UI | Encoder knob | Adafruit #5527 black aluminum, Ø20 mm, 6 mm bore with set screw | SW1 | 1 | $2.95 | [Adafruit](https://www.adafruit.com/product/5527) |
| Output | Red/black 4 mm binding posts | Pomona 3760-2 red + 3760-0 black, 15 A each | J2 | 1 pair | $14.58 | [DigiKey red](https://www.digikey.com/en/products/detail/pomona-electronics/3760-2/1762504) + [Newark black](https://www.newark.com/pomona/3760-0/binding-post-turret-15a-black/dp/89F356) |
| MCU | Removable Pico headers | Bundled PCBWay kit under review; Adafruit #5584 short male strips + #5585 short sockets are the exact fallback. Two 1x20 strips per half, 2.54 mm pitch. | A1 | 1 set each | pending PCBWay | Pending PCBWay; fallback [Adafruit plugs](https://www.adafruit.com/product/5584) + [Adafruit sockets](https://www.adafruit.com/product/5585) |
| Fabrication and assembly | Exact-MPN PCB component sourcing | Components for one assembled board; Pico kit identification pending | T-8C2W887780C8 (Dec 25 quote) | 1 | $197.01 | PCBWay |
| Fabrication and assembly | Stencil/setup and assembly | One assembled board | T-8C2W887780C8 (Dec 25 quote) | 1 | $29.00 | PCBWay |
| Fabrication and assembly | Bare-board fabrication | Five PCBs total: one for assembly plus four bare spares | T-8C2W887780C8 (Dec 25 quote) | 1 | $32.20 | PCBWay |
| Fabrication and assembly | DHL DDP shipping | Estimated freight only | T-8C2W887780C8 (Dec 25 quote) | 1 | $33.62 | PCBWay |
| Fabrication and assembly | Prepaid import duty | Estimated duty; separate from freight | T-8C2W887780C8 (Dec 25 quote) | 1 | $119.43 | PCBWay |
| 3D printing | base.stl | PLA, about 61.7 g; material estimate at $20/kg | cad/stl files/base.stl | 1 | $1.23 | School 3D printer (local store) |
| 3D printing | cover.stl | PLA, about 79.2 g; material estimate at $20/kg | cad/stl files/cover.stl | 1 | $1.58 | School 3D printer (local store) |
| 3D printing | front-insert.stl | PLA, about 1.7 g; material estimate at $20/kg | cad/stl files/front-insert.stl | 1 | $0.03 | School 3D printer (local store) |
| 3D printing | oled-carrier.stl | PLA, about 3.1 g; material estimate at $20/kg | cad/stl files/oled-carrier.stl | 1 | $0.06 | School 3D printer (local store) |
| Output | Red and black output wires | 22 AWG stranded hook-up wire; one 25 ft spool red + one black | J2 | 2 spools | $11.90 | [SparkFun red](https://www.sparkfun.com/hook-up-stranded-wire-red-22-awg.html) + [SparkFun black](https://www.sparkfun.com/hook-up-stranded-wire-black-22-awg.html) |
| Hardware | PCB screws | M3 x 6 mm button head, 18-8 stainless | PCB mounts | 6 | $0.36 | [Bolt Depot](https://boltdepot.com/Product-Details?product=7218) |
| Hardware | Cover screws | M3 x 25 mm button head, 18-8 stainless | Cover | 6 | $0.54 | [Bolt Depot](https://boltdepot.com/Product-Details?product=15291) |
| Hardware | Hex nuts | M3, 5.5 mm across flats, 18-8 stainless | PCB and cover | 10 | $0.70 | [Bolt Depot](https://boltdepot.com/Product-Details?product=4773) |
| Hardware | OLED carrier screws | M2 x 5 mm self-tapping (200 pack; 4 used) | OLED carrier | 1 pack | $8.99 | [IMSCREWS](https://www.imscrews.com/products/imscrews-200-pcs-m2-x-5mm-black-self-tapping-screws-304-stainless-steel-phillips-pan-washer-head-natural-black-no-peeling-type-a-point-for-metal-wood-plastic) |
| Hardware | Front insert adhesive | 3M 467MP thin double-sided transfer tape, 1/2 in x 15 ft | Front insert | 1 | $10.39 | [DigiKey](https://www.digikey.com/en/products/detail/3m-tc/467MP-0-5-5/2649273) |
| Power input | USB-C PD charger | Owned 45W USB-C PD charger (15 V at 3 A); price reference Anker Nano 45W with cable | USB1 | 1 | $25.99 | [Anker (already own)](https://www.anker.com/products/a2692-45w-usb-c-fast-charger) |
| Power input | USB-C cable | Owned USB-C to USB-C cable, 3 A or better; comes with the referenced charger | USB1 | 1 | incl. with charger | Anker (already own) |
| Off-board orders | Non-PCBWay shipping and fees | Estimate: DigiKey $4.99 + Newark $9.99 (listed rates); Adafruit $9, SparkFun $9, Xpart $10, Bolt Depot $8 (estimates); IMSCREWS $0 (estimate) |  | 1 | $50.98 | Various |

## AI Disclosure
During this project, I used AI to:
- Debug KiCad DRC and ERC errors.
- Research and pick compatible parts.
- Debug firmware code.
- Understand PCB and schematic connections.
- Learn KiCad interface.
- Help with BOM pricing

## License

[MIT](LICENSE) — Enjoy!
