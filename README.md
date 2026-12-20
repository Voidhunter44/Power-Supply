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

The `CH224K` asks the USB-C charger for 15 V. The eFuse in it limits current before power goes to `MP8859`, which step the voltage up or down.

The Raspberry Pi Pico sets the voltage and current limit. The `INA226` reads the voltage at the posts and measures current. The OLED shows those readings next to the settings. I used two inner layers on the board so ground has a layer to itself and the power lines have room.

The posts are behind a relay that's open by default. The Pico has to check the settings and show the output, and the front switch has to be on. After startup, I have to turn the switch off and back on before the posts can turn on again.

## How to Build It

### Firmware

1. In the Arduino IDE, add the [Arduino-Pico board package](https://arduino-pico.readthedocs.io/en/latest/install.html) by Earle Philhower. Select **Raspberry Pi Pico** as the board.
2. Install **U8g2** from Library Manager for the full code with the OLED.
3. Put `PA1.ino` in a folder named `PA1`. Open it in the app and click **Verify** to compile. Plug the Pico in and upload it. 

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
**Estimated total:** **$105.86 USD** ($49.93 board + $55.93 off-board).

| Subsystem | Part / Component | Specific Model / Value | LCSC / Ref | Qty | Est. Cost | Suggested Vendor |
| --- | --- | --- | --- | ---: | ---: | --- |
| USB-C PD input | USB-C PD receptacle | GCT `USB4105-GF-A`; 48 V DC, 5 A total on VBUS | USB1 / `C3020560` | 1 | $0.80 | [DigiKey](https://www.digikey.com/en/products/detail/gct/USB4105-GF-A/11198441) |
| USB-C PD input | USB-C PD sink controller | WCH `CH224K`; ESSOP-10 with exposed ground pad | U1 / `C970725` | 1 | $0.52 | [Ebee](https://www.ebee.com/product-detail/wch-jiangsu-qin-heng-ch224k_507945.html) |
| USB-C PD input | CH224K VDD feed resistor | Panasonic `ERJ-P08F1001V`; 1 kΩ, ±1%, 0.66 W, 1206 | R1 / `C4261071` | 1 | $0.02 | [LCSC](https://www.lcsc.com/product-image/C4261071.html) |
| USB-C PD input | 15 V PD request resistor | Yageo `RC0603FR-0756KL`; 56 kΩ, ±1%, 0603 | R2 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0756KL/2827626) |
| USB-C PD input | VBUS sense resistor | Yageo `RC0603FR-0710KL`; 10 kΩ, 0603 | R6 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0710KL/726880) |
| USB-C PD input | Raw input capacitor | TDK `C3225X7R1H475K250AB`; 4.7 µF, 50 V X7R, 1210 | C1 | 1 | $0.31 | [Newark](https://www.newark.com/tdk/c3225x7r1h475k250ab/cap-mlcc-smd-4-7uf-50v-x7r/dp/05X9909) |
| USB-C PD input | Raw input bypass | TDK `C1608X7R1H104K080AA`; 100 nF, 50 V X7R, 0603 | C2, C25 / `C72453` | 2 | $0.20 | [DigiKey via TrustedParts](https://www.trustedparts.com/en/part/tdk/C1608X7R1H104K080AA) |
| USB-C PD input | PD controller VDD bypass | TDK `C2012X7R1H105K125AB`; 1 µF, 50 V X7R, 0805 | C3 / `C3867006` | 1 | $0.10 | [Newark](https://www.newark.com/tdk/c2012x7r1h105k125ab/multilayer-ceramic-capacitor-c/dp/05X9890) |
| Input protection and startup | Latching input eFuse | TI `TPS259470LRPWR`; RPW VQFN-HR-10 | U5 / `C3662793` | 1 | $1.95 | [DigiKey](https://www.digikey.com/en/products/detail/texas-instruments/TPS259470LRPWR/14124014) |
| Input protection and startup | Standby 3.3 V regulator | TI `TPS70933DBVR`; SOT-23-5 | U6 / `C89347` | 1 | $0.33 | [LCSC](https://www.lcsc.com/product-image/C89347.html) |
| Input protection and startup | PD/UV qualification logic | TI `SN74LVC1G57DBVR`; SOT-23-6 | U7 / `C485080` | 1 | $0.40 | [LCSC](https://www.lcsc.com/product-image/C485080.html) |
| Input protection and startup | UV comparator and reference | TI `TLV3011BIDBVR`; SOT-23-6; open-drain output | U8 / `C20345920` | 1 | $2.04 | [LCSC](https://www.lcsc.com/product-image/C20345920.html) |
| Input protection and startup | PD and UV pull-ups | Yageo `RC0603FR-0710KL`; 10 kΩ, 0603 | R7, R10 | 2 | $0.20 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0710KL/726880) |
| Input protection and startup | UV divider upper resistor | Yageo `RT0603BRD0797K6L`; 97.6 kΩ, ±0.1%, 0603 | R8 / `C861608` | 1 | $0.04 | [LCSC](https://www.lcsc.com/product-image/C861608.html) |
| Input protection and startup | UV and OV divider lower resistors | Yageo `RT0603BRD0710KL`; 10 kΩ, ±0.1%, 0603 | R9, R13 / `C95204` | 2 | $0.20 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RT0603BRD0710KL/1072198) |
| Input protection and startup | eFuse enable pull-down | Yageo `RC0603FR-07100KL`; 100 kΩ, 0603 | R11 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-07100KL/726889) |
| Input protection and startup | OV divider upper resistor | Panasonic `ERA-3AEB1273V`; 127 kΩ, ±0.1%, 0603 | R12 | 1 | $0.10 | [TME](https://www.tme.com/us/en-us/details/era3aeb1273v/smd-resistors/panasonic/) |
| Input protection and startup | Input current-limit resistor | Yageo `RC0603FR-131K3L`; 1.30 kΩ, ±1%, 0603 | R14 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-131K3L/17021398) |
| Input protection and startup | Stage-enable pull-up | Yageo `RC0603FR-0715KL`; 15 kΩ, 0603 | R15 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0715KL/726953) |
| Input protection and startup | Standby regulator input cap | TDK `C2012X7R1H105K125AB`; 1 µF, 50 V X7R, 0805 | C17 / `C3867006` | 1 | $0.10 | [Newark](https://www.newark.com/tdk/c2012x7r1h105k125ab/multilayer-ceramic-capacitor-c/dp/05X9890) |
| Input protection and startup | Standby regulator output cap | TDK `C2012X7R1E475K125AB`; 4.7 µF, 25 V X7R, 0805 | C18 | 1 | $0.43 | [TME](https://www.tme.com/us/en-us/details/c2012x7r1e475kab/mlcc-smd-capacitors/tdk/c2012x7r1e475k125ab/) |
| Input protection and startup | Standby logic decoupling | TDK `C1608X7R1H104K080AA`; 100 nF, 0603 | C19, C20 / `C72453` | 2 | $0.20 | [DigiKey via TrustedParts](https://www.trustedparts.com/en/part/tdk/C1608X7R1H104K080AA) |
| Input protection and startup | eFuse slew-rate capacitor | Samsung `CL10B472KB8NNNC`; 4.7 nF, 50 V X7R, 0603 | C21 / `C1621` | 1 | $0.17 | [TME](https://www.tme.eu/en/details/cl10b472kb8nnnc/mlcc-smd-capacitors/samsung/) |
| Input protection and startup | Protected VIN bulk capacitor | Panasonic `EEU-FR1V101`; 100 µF, 35 V, radial Ø8 mm / 3.50 mm pitch | C29 | 1 | $0.71 | [DigiKey](https://www.digikey.com/en/products/detail/panasonic-industry/EEU-FR1V101/9921024) |
| 5 V logic power | Auxiliary 5 V buck converter | Diodes Inc. `AP63205WU-7`; TSOT-23-6 | U2 / `C2071056` | 1 | $0.47 | [LCSC](https://www.lcsc.com/product-image/C2071056.html) |
| 5 V logic power | Auxiliary buck inductor | Coilcraft `XAL7030-472MEC`; 4.7 µH shielded | L1 / `C19191671` | 1 | $5.47 | [LCSC](https://www.lcsc.com/product-image/C19191671.html) |
| 5 V logic power | Auxiliary buck input capacitor | TDK `C3225X7R1H106K250AC`; 10 µF, 50 V X7R, 1210 | C4 / `C2181731` | 1 | $1.02 | [DigiKey](https://www.digikey.com/en/products/detail/tdk/C3225X7R1H106K250AC/10413509) |
| 5 V logic power | Auxiliary bootstrap capacitor | TDK `C1608X7R1H104K080AA`; 100 nF, 50 V X7R, 0603 | C5 / `C72453` | 1 | $0.10 | [DigiKey via TrustedParts](https://www.trustedparts.com/en/part/tdk/C1608X7R1H104K080AA) |
| 5 V logic power | Auxiliary output capacitors | TDK `C3225X7R1H226M250AC`; 22 µF, 50 V X7R, 1210 | C6, C7 / `C56283271` | 2 | $2.98 | [DigiKey](https://www.digikey.com/en/products/detail/tdk/C3225X7R1H226M250AC/30400678) |
| 5 V logic power | Pico VSYS isolation diode | Vishay `SS14-E3/61T`; 40 V / 1 A Schottky, SMA | D1 / `C47460` | 1 | $0.09 | [LCSC](https://www.lcsc.com/product-image/C47460.html) |
| Buck-boost stage | Programmable buck-boost converter | MPS `MP8859GQ-0000-Z`; MPS QFN-16, 3 × 3 mm | U3 / `C5439043` | 1 | $3.60 | [JLCPCB](https://jlcpcb.com/partdetail/Mps-MP8859GQ_0000Z/C5439043) |
| Buck-boost stage | Main power inductor | Coilcraft `XAL7030-472MEC`; 4.7 µH shielded | L2 / `C19191671` | 1 | $5.47 | [LCSC](https://www.lcsc.com/product-image/C19191671.html) |
| Buck-boost stage | Buck-boost input ceramic | TDK `C3225X7R1H226M250AC`; 22 µF, 50 V X7R, 1210 | C8 / `C56283271` | 1 | $1.49 | [DigiKey](https://www.digikey.com/en/products/detail/tdk/C3225X7R1H226M250AC/30400678) |
| Buck-boost stage | Input/output high-frequency and bootstrap caps | TDK `C1608X7R1H104K080AA`; 100 nF, 50 V X7R, 0603 | C9, C11, C12, C15 / `C72453` | 4 | $0.40 | [DigiKey via TrustedParts](https://www.trustedparts.com/en/part/tdk/C1608X7R1H104K080AA) |
| Buck-boost stage | Converter VCC bypass | TDK `C2012X7R1H105K125AB`; 1 µF, 50 V X7R, 0805 | C10 / `C3867006` | 1 | $0.10 | [Newark](https://www.newark.com/tdk/c2012x7r1h105k125ab/multilayer-ceramic-capacitor-c/dp/05X9890) |
| Buck-boost stage | Converter output ceramics | TDK `C3225X7R1H106K250AC`; 10 µF, 50 V X7R, 1210 | C13, C14 / `C2181731` | 2 | $2.04 | [DigiKey](https://www.digikey.com/en/products/detail/tdk/C3225X7R1H106K250AC/10413509) |
| Buck-boost stage | Converter output bulk cap | Panasonic `EEU-FR1V101`; 100 µF, 35 V, radial Ø8 mm / 3.50 mm pitch | C26 | 1 | $0.71 | [DigiKey](https://www.digikey.com/en/products/detail/panasonic-industry/EEU-FR1V101/9921024) |
| Buck-boost stage | Converter OC set resistor | Yageo `RC0603FR-0721K5L`; 21.5 kΩ, 0603 | R16 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0721K5L/727050) |
| Buck-boost stage | Converter OC filter capacitor | Samsung `CL10B223KB8NNNC`; 22 nF, 50 V X7R, 0603 | C22 / `C21122` | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/samsung-electro-mechanics/CL10B223KB8NNNC/3886762) |
| Current and voltage sensing | Digital current/voltage monitor | TI `INA226AIDGSR`; DGS VSSOP-10 | U4 / `C49851` | 1 | $0.67 | [LCSC](https://www.lcsc.com/product-image/C49851.html) |
| Current and voltage sensing | Kelvin shunt resistor | Vishay `WSLP2512R0100FEA`; 10 mΩ, ±1%, 2512 | R5 / `C241862` | 1 | $0.71 | [LCSC](https://www.lcsc.com/product-image/C241862.html) |
| Current and voltage sensing | INA226 bypass capacitor | TDK `C1608X7R1H104K080AA`; 100 nF X7R, ≥16 V, 0603 | C16 / `C72453` | 1 | $0.10 | [DigiKey via TrustedParts](https://www.trustedparts.com/en/part/tdk/C1608X7R1H104K080AA) |
| Microcontroller and UI | Raspberry Pi Pico (RP2040) | Raspberry Pi `SC0915`; SC0915 | A1 | 1 | $4.00 | [TME](https://www.tme.com/us/en-us/details/sc0915/raspberry-pi-embedded/raspberry-pi/raspberry-pi-pico/) |
| Microcontroller and UI | I²C pull-up resistors | Yageo `RC0603FR-074K7L`; 4.7 kΩ, ±1%, 0603 | R3, R4 / `C99782` | 2 | $0.20 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-074K7L/727212) |
| Microcontroller and UI | PCB I²C/display header | Samtec `TSW-104-07-G-S`; 1×4, 2.54 mm, vertical | J1 | 1 | $0.97 | [DigiKey](https://www.digikey.com/en/products/detail/samtec-inc/TSW-104-07-G-S/1101323) |
| Microcontroller and UI | Rotary encoder with push switch | Alps Alpine `EC11E15244G1`; Vertical 20 mm shaft, mechanical candidate | SW1 / `C370970` | 1 | $2.41 | [LCSC](https://www.lcsc.com/product-image/C370970.html) |
| Microcontroller and UI | PCB output-enable switch header | Samtec `TSW-102-07-G-S`; 1×2, 2.54 mm, vertical | J3 | 1 | $0.19 | [DigiKey](https://www.digikey.com/en/products/detail/samtec-inc/TSW-102-07-G-S/1101325) |
| Output interlock and relay | Normally-open output disconnect | Omron `G5LE-1 DC5`; 5 V coil, SPDT relay; use NO contacts | K1 / `C152704` | 1 | $1.87 | [DigiKey](https://www.digikey.com/en/products/detail/omron-electronics-inc-emc-div/G5LE-1-DC5/280368) |
| Output interlock and relay | Relay coil driver | AOS `AO3400A`; N-channel MOSFET, SOT-23 | Q1 / `C20917` | 1 | $0.08 | [LCSC](https://www.lcsc.com/product-image/C20917.html) |
| Output interlock and relay | Relay coil flyback diode | Vishay `SS14-E3/61T`; 40 V / 1 A Schottky, SMA | D3 / `C47460` | 1 | $0.09 | [LCSC](https://www.lcsc.com/product-image/C47460.html) |
| Output interlock and relay | Output switch Schmitt inverter | TI `SN74LVC1G14DBVR`; SOT-23-5 | U9 / `C7835` | 1 | $0.06 | [LCSC](https://www.lcsc.com/product-image/C7835.html) |
| Output interlock and relay | Relay enable 3-input AND | TI `SN74LVC1G11DBVR`; SOT-23-6 | U10 / `C22046` | 1 | $0.13 | [LCSC](https://www.lcsc.com/product-image/C22046.html) |
| Output interlock and relay | Output arm D flip-flop | TI `SN74LVC1G175DBVR`; SOT-23-6 | U11 / `C128412` | 1 | $0.18 | [LCSC](https://www.lcsc.com/product-image/C128412.html) |
| Output interlock and relay | ALT / AUX Schmitt buffers | TI `SN74LVC1G17DBVR`; SOT-23-5 | U12, U15 / `C7836` | 2 | $0.36 | [LCSC](https://www.lcsc.com/product-image/C7836.html) |
| Output interlock and relay | Arm clear AND gate | TI `SN74LVC1G08DBVR`; SOT-23-5 | U13 | 1 | $0.12 | [DigiKey](https://www.digikey.com/en/products/detail/texas-instruments/SN74LVC1G08DBVR/385718) |
| Output interlock and relay | AUX-good comparator and reference | TI `TLV3012BIDBVR`; SOT-23-6 | U14 / `C20345924` | 1 | $2.04 | [LCSC](https://www.lcsc.com/product-image/C20345924.html) |
| Output interlock and relay | Logic bias and AUX divider bottom | Yageo `RC0603FR-0710KL`; 10 kΩ, 0603 | R17, R18, R19, R24 | 4 | $0.40 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0710KL/726880) |
| Output interlock and relay | Relay gate series resistor | Yageo `RC0603FR-07100RL`; 100 Ω, 0603 | R20 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-07100RL/726888) |
| Output interlock and relay | Relay gate pull-down | Yageo `RC0603FR-07100KL`; 100 kΩ, 0603 | R21 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-07100KL/726889) |
| Output interlock and relay | AUX-good divider upper resistor | Yageo `RC0603FR-0726K1L`; 26.1 kΩ, 0603 | R23 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0726K1L/727092) |
| Output interlock and relay | Relay interlock/logic decoupling | TDK `C1608X7R1H104K080AA`; 100 nF, 0603 | C23, C24, C30, C31, C32, C33, C34 / `C72453` | 7 | $0.70 | [DigiKey via TrustedParts](https://www.trustedparts.com/en/part/tdk/C1608X7R1H104K080AA) |
| Output terminals | PCB output screw terminal | Phoenix Contact `1715721`; 5.08 mm two-position Phoenix terminal | J2 / `C480516` | 1 | $0.51 | [LCSC](https://www.lcsc.com/product-image/C480516.html) |
| Output terminals | Output negative-transient clamp diode | Vishay `SS34-E3/57T`; 40 V / 3 A Schottky, SMC | D2 / `C13354` | 1 | $0.28 | [LCSC](https://www.lcsc.com/product-image/C13354.html) |
| Output terminals | Post-output bleeder | Yageo `RC0603FR-0710KL`; 10 kΩ, 0603 | R22 | 1 | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0710KL/726880) |

## Off-board hardware

| Subsystem | Part / Component | Specific Model / Value | LCSC / Ref | Qty | Est. Cost | Suggested Vendor |
| --- | --- | --- | --- | ---: | ---: | --- |
| UI | 2.42-inch green OLED + header and leads | HiLetgo SSD1309, 128×64, native 4-pin I²C (GND / VDD / SCL / SDA), 3.3 V; Samtec `TSW-104-07-G-S` 2.54 mm male header for the OLED end of the cable (separate from the PCB-mounted J1 header) and Adafruit #266 female–female leads | Mates with J1 | 1 display + 1 header + 1 lead pack | $21.91 | [Xpart](https://xpart.org/product/hiletgo-2-42-ssd1309-128x64-color-green-oled-display-module-2-42-inch-oled-lcd-display-module-iic-i2c-4-pin/) + [DigiKey header](https://www.digikey.com/en/products/detail/samtec-inc/TSW-104-07-G-S/1101323) + [DigiKey leads](https://www.digikey.com/en/products/detail/adafruit-industries-llc/266/5629427) |
| UI | Output-enable panel switch and harness | C&K 7101SYZBE maintained toggle; Adafruit #1003 2.54 mm two-pin pigtail | J3 | 1 switch + 1 pack of 4 | $14.29 | [DigiKey](https://www.digikey.com/en/products/detail/littelfuse-c-k/7101SYZBE/13113) + [Adafruit](https://www.adafruit.com/product/1003) |
| UI | Encoder knob | Adafruit #5527 black aluminum, Ø20 mm, 6 mm bore with set screw | SW1 | 1 | $2.95 | [Adafruit](https://www.adafruit.com/product/5527) |
| Output | Red/black 4 mm binding posts | Pomona 3760-2 red + 3760-0 black, 15 A each | J2 | 1 pair | $14.58 | [DigiKey red](https://www.digikey.com/en/products/detail/pomona-electronics/3760-2/1762504) + [Newark black](https://www.newark.com/pomona/3760-0/binding-post-turret-15a-black/dp/89F356) |
| MCU | Removable Pico headers | Adafruit #5584 short male pins + #5585 matching sockets, two 20-pin rows each | A1 | 1 set each | $2.20 | [Adafruit plugs](https://www.adafruit.com/product/5584) + [Adafruit sockets](https://www.adafruit.com/product/5585) |

## AI Disclosure
During this project, I used AI to:
- Debug KiCad DRC and ERC errors.
- Research and pick compatible parts.
- Debug firmware code.
- Understand PCB and schematic connections.
- Learn KiCad interface.

## License

[MIT](LICENSE) — Enjoy!
