# Project Journal: Programmable Bench Power Supply

## Session 1: December 17, 2026 — Project Planning, KiCad Setup & Full Schematic
**Time Spent:** Started at 12:30 PM - Finished at 6:30 PM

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

| | | | |
| :---: | :---: | :---: | :---: |
| ![pic0](/images/miscellaneous/image.png) | ![pic1](/images/kicad/installation/pic1.png) | ![pic2](/images/kicad/installation/pic2.png) | ![pic3](/images/kicad/installation/pic3.png) |
| ![pic4](/images/kicad/installation/pic4.png) | ![pic5](/images/kicad/installation/pic1.png) | ![pic7](/images/kicad/schematic/pic7.png) | ![pic8](/images/kicad/schematic/pic8.png) |
| ![pic9](/images/kicad/schematic/pic9.png) | ![pic10](/images/kicad/schematic/pic10.png) | ![pic11](/images/kicad/schematic/pic11.png) | ![pic12](/images/kicad/schematic/pic12.png) 



---

## Session 2: December 17, 2026 — Schematic ERC & Footprint Assignment
**Time Spent:** Started at 8:30 PM - Finished at 11:30 PM

### What I Did
- Finished wiring the output stage of the `MP8859GQ-0000-Z`, including the `10mΩ` current shunt resistor (`R5`), `INA226AIDGSR` voltage/current monitor, and `SS34` output diode.
- Added `PWR_FLAG` symbols to the `+20V` and `VSYS_5V` nets so KiCad could properly recognize the incoming power connections. I also added No-Connect flags to the unused Raspberry Pi Pico GPIO pins.
- Ran KiCad's Electrical Rules Checker (ERC) and worked through the remaining errors, mainly involving net label connections and power pins. After fixing them, the schematic passed with **0 errors**.
- Assigned footprints to all 35 components, including `0805`, `1206`, and `2512` SMD packages, SMA/SMB diodes, the EC11 rotary encoder, screw terminals, and pin headers.

### Challenges & Decisions
- **Pico `AGND` vs. `GND` Conflict:** I ran into an ERC error because KiCad's Raspberry Pi Pico symbol treats both `GND` and `AGND` as power output pins. Since these grounds are already connected internally on the Pico module, I marked `AGND` as No-Connect in the schematic to resolve the conflict.
- **Choosing the Shunt Resistor & Output Terminals:** I went with a `2512` footprint for the `10mΩ` shunt resistor to accommodate a higher-power resistor, and a 5.0mm Phoenix screw terminal (`J2`) for the output connections. Since the supply is designed to deliver up to 3A, I wanted to make sure the output connections were secure.

### Next Steps
- Move the completed schematic into KiCad's PCB Editor, import all 35 components, configure the 4-layer board stackup, and start arranging and routing the traces.

![Schematic](/images/Draft%201/Schematic.png)


| ![pic14](/images/kicad/schematic/erc/pic14.png) | ![pic15](/images/kicad/schematic/erc/pic15.png) |
| :---: | :---: |

*Above are KiCad ERC report errors and warnings [exported from KiCAD].*

---

## Session 3: December 17–18, 2026 — 4-Layer PCB Routing, DRC & Gerber Export
**Time Spent:** Started at 11:45 PM - Finished at 3:30 AM

### What I Did
- Moved all 35 components from the schematic into KiCad's PCB Editor and set up an `85mm × 65mm` board with four copper layers: `F.Cu`, `In1.Cu`, `In2.Cu`, and `B.Cu`. I also added four M3 mounting holes, one at each corner.
- Set up two net classes to handle the different trace widths: `Power` (`0.8mm`) for the higher-current connections and `Default` (`0.25mm`) for the remaining connections.
- Used the two inner copper layers for dedicated ground and power planes, with `GND` on `In1.Cu` and `+3V3` on `In2.Cu`. I then routed the remaining signal and power connections across the front and back copper layers until KiCad showed **0 unrouted nets**.
- Ran the Design Rules Checker (DRC), fixed the remaining issues, and got the board to pass with **0 errors**. After that, I checked the 3D PCB view to make sure the component placement looked right and exported the Gerber files and `Power-Supply-PCB.step` for manufacturing and enclosure design.

### Challenges & Decisions
- **Choosing a 4-Layer Board:** I decided to use four layers instead of trying to fit everything onto a 2-layer board. There was quite a bit going on around the `MP8859` switching regulator, so having dedicated inner layers for ground and power helped keep the routing more organized and reduced congestion on the outer layers.
- **USB-C Footprint Clearances:** I also had to check the clearances around the `TYPE-C-31-M-12` connector footprint, especially its internal alignment holes. Since I imported this footprint through the EasyEDA library, I wanted to make sure the dimensions and clearances were suitable for the PCB manufacturing process. I also checked for silkscreen markings overlapping the board edges.

### Next Steps
- Import `Power-Supply-PCB.step` into **Fusion 360** and start designing the enclosure. I'll need to account for the USB-C input, Pico USB port, 1.3" OLED, rotary encoder, output enable switch, and 4mm banana plug posts. I'll also need to make sure the enclosure leaves enough room for the PCB mounting points and components.

|![PCB](/images/Draft%201/PCB.png) | ![PCB](/images/Draft%201/PCB-3D.png) |
| :---: | :---: |

*Above are the final design pictures of the PCB *


| ![pic16](/images/kicad/pcb/pic16.png) | ![pic17](/images/kicad/pcb/pic17.png) | ![pic18](/images/kicad/pcb/pic18.png) | ![pic19](/images/kicad/pcb/pic19.png) |
| :---: | :---: | :---: | :---: |
| ![pic20](/images/kicad/pcb/pic20.png) | ![pic21](/images/kicad/pcb/pic21.png) | ![pic22](/images/kicad/pcb/pic22.png) | ![pic23](/images/kicad/pcb/pic23.png) |
| ![pic24](/images/kicad/pcb/pic24.png) | ![pic25](/images/kicad/pcb/pic25.png) | ![pic26](/images/kicad/pcb/pic26.png) | ![pic27](/images/kicad/pcb/pic27.png) |
| ![pic28](/images/kicad/pcb/pic28.png) | ![pic29](/images/kicad/pcb/pic29.png) | ![pic30](/images/kicad/pcb/pic30.png) | ![pic31](/images/kicad/pcb/pic31.png) | | | |

*Above are the picture of process of designing the PCB *


---

## Session 4: December 18, 2026 — Design Review & Power Architecture Revisions
**Time Spent:** Started at 9:30 AM - Finished at 12:00 PM


### What I Did
- Before moving on to Fusion 360, I decided to take another look at the entire design. During the review, I found several issues in the USB-C input, output enable circuit, and voltage/current sensing sections that needed to be addressed before moving forward.
- Documented the schematic and BOM changes needed for the next revision:

| Block | What I noticed | What I planned to change |
| --- | --- | --- |
| **USB-C PD Input** | The rail was labeled `+20V`, but the `24kΩ` resistor on the `CH224K` requests 12V. The VBUS sense wiring needed a fix too. | Change the request to 15V with a `56kΩ` resistor on the `CH224K`, fix the VBUS sense wiring, and add an input check and eFuse before the main power stage turns on. |
| **Output Enable** | The switch told the Pico the output was off, but it didn't disconnect the posts. The converter could still put its 5V startup output on the posts. | Add a normally open relay and require both the front switch and a deliberate arm signal from the Pico. |
| **Voltage & Current** | The `MP8859` was already adjustable and the `INA226` could measure current, but the `OC` pin was unwired. | Add the current-limit network, change the output capacitor bank, and have the `INA226` read voltage at the posts after the relay. |

### Challenges & Decisions
- **15V in, 20V out:** Request 15V from the USB-C supply and use the buck-boost converter for a **20.00V output setpoint**.
- **Current at 20V:** With the input limited to about 2.6A at 15V, around 1.7A at 20V is the planning estimate. I'm not keeping the old 3A target at 20V for this revision.

### Next Steps
- Make the schematic changes in KiCad, review the updated parts list, and run ERC before starting the PCB.

![Schematic](/images/kicad/schematic/pic34.jpg)

*Above is the picture of one of the parts that was being reviewed *

![Notes Draft](/images/kicad/schematic/pic35.png)

*Above is the picture of the draft of the notes that are written in here *

---


## Session 5: December 18, 2026 — Revised KiCad Schematic
**Time Spent:** Started at 2:00 PM - Finished at 6:30 PM

### What I Did
- Updated the schematic while keeping the Raspberry Pi Pico, front-panel controls, `MP8859`, and `INA226` from the previous revision. I also reworked the USB-C input block. It now requests 15V through a `56kΩ` resistor on the `CH224K`, uses the corrected VBUS sense wiring, and includes a `TPS259470L` eFuse with an input current limit of approximately 2.6A.
- Redesigned the output enable circuit by adding a normally open relay and a hardware latch that requires an explicit arm signal from the Pico. I also added a `TLV3012BIDBVR` to monitor the 5V auxiliary rail. The latch can reset if that rail is lost or if certain `MP8859` fault alerts are triggered.
- Added the `MP8859` output current-limit network using `R16` and `C22`. I also revised the output capacitor bank to use two `10µF` capacitors (`C13` and `C14`) alongside a `100µF` bulk capacitor (`C26`).
- Moved the `INA226` voltage sensing connection to the output posts, after the relay, so the voltage monitor measures the actual voltage being delivered at the terminals.
- Updated BOM to match the current architecture.

### Challenges & Decisions
- **Output Enable Logic:** I kept the 5V auxiliary rail monitoring separate from the converter's own ready status. The firmware will need to read back the converter's configuration and status before sending the arm signal.
- **Finalizing Capacitor Footprints:** I haven't assigned a footprint to `C26` yet because I still need to choose the exact capacitor. Its package and land pattern will depend on the component I select, so I'd rather finalize that before moving on to PCB placement and routing.
- **USB-C Connector Rating:** While looking at the companies website I realized that the conector was ratehd for 5V / 3A; so I switched it out for `USB4105-GF-A` so it can handle 15V load.

### Next Steps
- Verify the remaining footprints, including the exact land pattern for `C26`. After that, begin placing components, route the power paths and `INA226` sense traces, and run DRC when the PCB is finished.

![PCB](/images/Draft%202/Schematic.png)

*Above is the picture of final redesigned Schematic *

---


## Session 6: December 18, 2026 — BOM Finalization, PCB Placement & Routing
**Time Spent:** Started at 6:30 PM - Finished at 11:00 PM

### What I Did
- Finished placing all 84 footprints on the `85mm × 65mm` PCB. I arranged the USB-C connector along the rear edge, the Pico on the left, the converter stages near the center, and the shunt, INA226, and relay on the right. I kept the user controls along the front edge so they can be connected easily once the board is inside the enclosure.
- Completed the routing across all four copper layers, with **766 track segments, 132 vias, and 0 unrouted connections**.
- Finished PCB as a whole

### Challenges & Decisions
- **Choosing the PCB Stackup:** I decided to stick with four layers instead of trying to fit everything onto a two-layer board. The first inner layer is specifically a solid GND plane, while the second is the power distribution for `+3V3`, `VIN`, and `5V`.
- **INA226 Footprint:** The original footprint had DRC violations because the pad spacing was too small for my board's clearance rules (`0.15mm` versus the required `0.20mm`). I replaced it with a footprint based on TI's recommended `0.30mm × 1.45mm` land pattern, which passed all seven violations.
- **USB-C Connector Locating Holes:** Two DRC violations remain around the USB-C connector's locating holes. The holes are `0.194mm` from nearby copper, below the board's `0.25mm` clearance rule. But, their positions match GCT's mechanical drawing, and they are used for plastic connections instead of electrical connections.
- **PCB Layout Direction:** I kept the revised connector arrangement, with USB-C at the back and the controls at the front, instead of trying to match the original revision. This also allowed me to keep the high-current paths relatively short.

### Next Steps
- Start designing the enclosure in Fusion 360 around the finalized PCB dimensions and component positions.
- Do another deep audit of the parts, PCB, and enclosure before submission.
- Once the board is assembled, begin bench testing the 15V USB-C PD negotiation, protection circuits, and adjustable output under load.

| ![PCB](/images/Draft%202/PCB-3D.png) | ![PCB](/images/Draft%202/PCB.png) |
| :--: | :--: |

*Above are the picture of final redesigned PCB *

---


## Session 7: December 18–19, 2026 — Fusion 360 Enclosure Design
**Time Spent:** Started at 11:00 PM - Finished at 2:30 AM

### What I Did
- Designed a 3D-printed enclosure around the PCB using Fusion 360. I went with a console-style design that has a blackish body, orange front, a steeper screen angle, and a flat front ledge for the controls.
- Checked the enclosure to the actual PCB layout, which includes the four M3 mounting holes, rotary encoder and its push-button travel, rear USB-C openings, and internal component clearances.
- Exported the full Fusion assembly as a STEP file with the PCB inside. I also exported separate print files for the base, cover, orange trim, OLED carrier, and a small OLED window gauge.

### Challenges & Decisions
- **One Knob Instead of Two:** The board uses a single Alps rotary encoder with a built-in push switch. Pressing it will switch between voltage and current-limit adjustment, while turning it will change the selected value. The front toggle switch only disconnects the output posts, allowing the Pico and OLED to remain powered while USB-C is connected.
- **Choosing the Binding Posts:** I made sure that `Pomona 3760` binding posts are my best option. They support banana plugs, bare wires, and alligator clips, giving me some flexibility when connecting different things.
- **OLED Mount Is Still Provisional:** I couldn't find an exact mechanical drawing for the HiLetgo display module, so I built the carrier around a generic reference drawing. I'll print the small OLED window gauge first and test it first.

### Next Steps
- Start writing the firmware, including encoder press-to-switch functionality for voltage and current-limit adjustment, `MP8859` control over I2C, and `INA226` voltage/current readings on the OLED.


| | | | |
| :---: | :---: | :---: | :---: |
| ![Enclosure Without Top](/images/cad/enclosure%20without%20top.png) | ![Front Insert](/images/cad/front%20insert.png) | ![Base](/images/cad/base.png) | ![Filled Enclosure](/images/cad/filled%20enclosure.png) |
| ![Empty Enclosure](/images/cad/empty%20enclosure.png) | ![Carrier](/images/cad/carrier.png) | ![Cover](/images/cad/cover.png) | ![Gauge](/images/cad/gauge.png) |

*Above are the picture of final CADed parts *

---


## Session 8: December 19, 2026 - Pico and Regulator Setup
**Time Spent:** Started at 2:45 AM - Finished at 3:30 AM

### What I Did
- Set up I2C on the Pico using the pins from the PCB. I started with the `MP8859` and read its chip ID to make sure the Pico was looking at the right part.
- Added a short message in the Serial Monitor that shows if the regulator is ready, hot, or not answering. I checked those cases in a test without the board plugged in.

### Challenges & Decisions
- **Keeping the Output Off:** I left the relay off in this version. I wanted to check that the Pico could talk to the regulator without turning on the posts or changing the voltage yet.

### Next Steps
- Add the voltage and current settings, read the output with the `INA226`, and hook up the knob and front switch in the code.

![pic18](/images/code/code_part1.png)

---


## Session 9: December 19, 2026 - Output Controls and Readings
**Time Spent:** Started at 9:30 AM - Finished at 2:30 PM

### What I Did
- Added the voltage and current limit settings for the `MP8859`. I made sure the Pico reads the settings back before it lets the output turn on.
- Added the rotary encoder. I can press it to switch between volts and current limit, then turn it to change the setting. Turning it slowly gives me smaller changes in voltage.
- Read the voltage at the posts and the current through the shunt with the `INA226`. I put the readings and output state in the Serial Monitor so I could check them before adding the screen.

### Challenges & Decisions
- **Using the Front Switch:** If the switch is already on at startup, the posts stay off. I have to turn it off and back on. I kept the same rule after a fault so the output can't come back on by itself.
- **Setting the Current Limit:** I limited the higher current settings at the top end of the voltage range. The input can only supply so much power, so I didn't want the settings to give the impression that I can get the full current at every voltage.

### Next Steps
- Move the readings onto the OLED and test what happens if the screen stops answering.

![code_part1](images/code/code_part1.png) | ![code_part2(0)](images/code/code_part2(0).png) | ![code_part2(1)](images/code/code_part2(1).png) | ![code_part2(2)](images/code/code_part2(2).png) |
| :--: | :--: | :--: | :--: |

---

## Session 10: December 19, 2026 - OLED and Firmware Testing
**Time Spent:** Started at 2:30 PM - Finished at 3:30 PM

### What I Did
- Added code for `SSD1309` screen. It shows what I set, what the posts are actually reading, and if the output is on or off. I added a marker next to whichever setting the knob is changing.
- Tested the compiled Pico firmware in an emulator. I checked the knob, the front switch, the ends of the voltage range, and what the code does when the regulator or meter stops answering.
- Added finalized [BOM](bom.csv) making sure everything is correct.
- Updated [README.md](README.md) I list out the project details and specs, added AI declaration, added build insturctions, and linked images.

### Challenges & Decisions
- **Screen Losing Connection:** One missed reply from the OLED used to shut the output off. I changed it to wait for two misses in a row while it's running. The screen still has to answer before the output can turn on.
- **What the Emulator Can Check:** I could see what the firmware sent to the screen and check when it told the relay to turn off.

### Next Steps
- Buy, Build and Test

![code](/images/code/code_part3.png)

*Above is the picture of the updated code *

![csv](/images/miscellaneous/csv.png)

*Above is the picture of the updated bom.csv *

---

## Software Used: 
- FreeCAD and Fusion (Fusion wasn't working for a bit so I used FreeCAD)
- Arduino IDE
- KiCAD
- VS Code

```
Quick Note: Additional definitions and specific (technical) terms were pulled from Google.
```
