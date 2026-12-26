# Project Journal: Programmable Bench Power Supply

## Session 1: December 17, 2026 — Project Planning, KiCad Setup & Full Schematic
**Time Spent:** Started at 12:30 PM - Finished at 6:30 PM

### What I Did
- Set up the repo folders (`/pcb`, `/cad`, `/firmware`, `/images`).
- Figured out the main specs: **1.0V–20.5V adjustable output** (up to 3A), running off a **20V USB-C PD** input.
- Installed **KiCad 10** and got the **impartGUI** plugin (`KICAD_3RD_PARTY` + `EasyEDA` symbol/footprint libraries) working so I could pull in LCSC parts.
- Placed and wired the four main parts of the schematic:
  1. **USB-C PD Input:** 16-pin USB-C receptacle (`TYPE-C-31-M-12`) + `CH224K` PD sink controller with a `24kΩ` resistor to ask for 20V.
  2. **5V Logic Rail:** `AP63205WU` buck converter (`20V -> 5V`) feeding the Raspberry Pi Pico's `VSYS` pin through an `SS14` Schottky diode.
  3. **Control & UI:** Raspberry Pi Pico (`RP2040`), `4.7kΩ` I2C pull-up resistors, 4-pin header for a `1.3" OLED`, `EC11` rotary encoder with a push switch, and an output enable toggle switch.
  4. **Programmable Buck-Boost & Sensing:** `MP8859GQ-0000-Z` I2C buck-boost converter + `INA226AIDGSR` voltage/current monitor with a `10mΩ` shunt resistor and `SS34` output diode.

### Challenges & Decisions
- **Switched MCU to Raspberry Pi Pico:** Decided to use a full Raspberry Pi Pico board instead of a bare RP2040 QFN chip so it's way easier to hand-solder and I don't have to route the crystal and flash chip myself.
- **Switched Buck-Boost IC (`TPS55288` -> `MP8859GQ-0000-Z`):** Saw that the `TPS55288` needed external high-side and low-side MOSFETs, so I swapped to the `MP8859GQ-0000-Z` since it has all four MOSFETs built in and adjusts from 1.0V to 20.47V in 10mV steps over I2C.
- **Added Reverse-Power Protection:** Put an `SS14` Schottky diode between the 5V buck output and Pico `VSYS` so plugging a USB cable into the Pico to flash code won't send power backward into the regulator.

### Next Steps
- Finish wiring the output shunt (`R5`) and `INA226` sense lines in Block 4, put No-Connect flags on unused Pico pins, and pass KiCad's ERC.
- Assign PCB footprints and start routing traces manually on a 4-layer PCB.

| | | | |
| :---: | :---: | :---: | :---: |
| ![pic0](/images/miscellaneous/image.png) | ![pic1](/images/kicad/installation/pic1.png) | ![pic2](/images/kicad/installation/pic2.png) | ![pic3](/images/kicad/installation/pic3.png) |
| ![pic4](/images/kicad/installation/pic4.png) | ![pic5](/images/kicad/installation/pic1.png) | ![pic7](/images/kicad/schematic/pic7.png) | ![pic8](/images/kicad/schematic/pic8.png) |
| ![pic9](/images/kicad/schematic/pic9.png) | ![pic10](/images/kicad/schematic/pic10.png) | ![pic11](/images/kicad/schematic/pic11.png) | ![pic12](/images/kicad/schematic/pic12.png) | 



---

## Session 2: December 17, 2026 — Schematic ERC & Footprint Assignment
**Time Spent:** Started at 8:30 PM - Finished at 11:30 PM

### What I Did
- Finished wiring the output side of the `MP8859GQ-0000-Z`, including the `10mΩ` current shunt resistor (`R5`), `INA226AIDGSR` voltage/current monitor, and `SS34` output diode.
- Added `PWR_FLAG` symbols to the `+20V` and `VSYS_5V` nets so KiCad stopped complaining about power inputs, and threw No-Connect flags on the unused Pico GPIO pins.
- Ran KiCad's ERC and fixed the errors I got, mostly around net label connections and power pins, until it passed with **0 errors**.
- Assigned footprints to all 35 parts, including `0805`, `1206`, and `2512` SMD packages, SMA/SMB diodes, the EC11 rotary encoder, screw terminals, and pin headers.

### Challenges & Decisions
- **Pico `AGND` vs. `GND` Conflict:** Hit an ERC error because KiCad's Pico symbol treats both `GND` and `AGND` as power outputs. Since they're already tied together on the Pico board itself, I put a No-Connect flag on `AGND` to clear the error.
- **Choosing the Shunt Resistor & Output Terminals:** Picked a `2512` footprint for the `10mΩ` shunt resistor so it can handle higher power, and a 5.0mm Phoenix screw terminal (`J2`) for the output so the wires stay secure up to 3A.

### Next Steps
- Bring the schematic into KiCad's PCB Editor, pull in all 35 parts, set up the 4-layer stackup, and start placing and routing everything.

![Schematic](/images/Draft%201/Schematic.png)


| ![pic14](/images/kicad/schematic/erc/pic14.png) | ![pic15](/images/kicad/schematic/erc/pic15.png) |
| :---: | :---: |

*Above are KiCad ERC report errors and warnings [exported from KiCAD].*

---

## Session 3: December 17–18, 2026 — 4-Layer PCB Routing, DRC & Gerber Export
**Time Spent:** Started at 11:45 PM - Finished at 3:30 AM

### What I Did
- Imported all 35 parts from the schematic into the PCB Editor and set up an `85mm × 65mm` board with four layers: `F.Cu`, `In1.Cu`, `In2.Cu`, and `B.Cu`. Added four M3 mounting holes in the corners.
- Made two net classes for trace widths: `Power` (`0.8mm`) for high-current traces and `Default` (`0.25mm`) for signals.
- Used the inner layers as power and ground planes (`GND` on `In1.Cu` and `+3V3` on `In2.Cu`), then routed the rest of the traces on the front and back layers until KiCad showed **0 unrouted nets**.
- Ran DRC, fixed the remaining clearance and silkscreen issues, and got **0 errors**. Checked the 3D view to make sure nothing collided, then exported the Gerbers and `Power-Supply-PCB.step` for the enclosure.

### Challenges & Decisions
- **Choosing a 4-Layer Board:** Went with 4 layers instead of trying to cram everything onto a 2-layer board. Things got pretty tight around the `MP8859` regulator, so having dedicated inner layers for ground and power kept the outer layers much cleaner.
- **USB-C Footprint Clearances:** Double-checked the clearances around the `TYPE-C-31-M-12` connector footprint, especially its internal alignment holes, since I pulled it from the EasyEDA library. Also made sure no silkscreen text crossed over the board edge.

### Next Steps
- Pull `Power-Supply-PCB.step` into **Fusion 360** and start modeling the enclosure around the USB-C port, Pico USB port, 1.3" OLED, rotary encoder, toggle switch, and 4mm banana posts.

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
- Before jumping into Fusion 360, I went back over the whole circuit and caught a few bugs in the USB-C input, output enable logic, and voltage/current sensing that I needed to fix first.
- Listed out what needed to change in the schematic and BOM for the next revision:

| Block | What I noticed | What I planned to change |
| --- | --- | --- |
| **USB-C PD Input** | I labeled the rail `+20V`, but a `24kΩ` resistor on the `CH224K` actually asks for 12V. The VBUS sense wiring also needed fixing. | Switch to a 15V request using a `56kΩ` resistor on the `CH224K`, fix the VBUS sense wiring, and add an input check and eFuse before the main power stage turns on. |
| **Output Enable** | The toggle switch only told the Pico the output was off—it didn't physically disconnect the posts, so the converter's 5V startup voltage could still show up at the output. | Add a normally open relay and require both the front switch and an explicit arm signal from the Pico before closing it. |
| **Voltage & Current** | The `MP8859` was adjustable and the `INA226` could read current, but I left the `OC` pin unwired. | Wire up the current-limit network, update the output capacitor bank, and move the `INA226` voltage sense to the posts after the relay. |

### Challenges & Decisions
- **15V in, 20V out:** Ask for 15V from the USB-C charger and let the buck-boost converter step it up to **20.00V** at the top end.
- **Current at 20V:** With the input capped around 2.6A at 15V, I'll get roughly 1.7A max at 20V, so I dropped the old 3A target at 20V for this revision.

### Next Steps
- Update the schematic in KiCad, check the new parts list, and run ERC before redoing the PCB.

![Schematic](/images/kicad/schematic/pic34.jpg)

*Above is the picture of one of the parts that was being reviewed *

![Notes Draft](/images/kicad/schematic/pic35.png)

*Above is the picture of the draft of the notes that are written in here *

---


## Session 5: December 18, 2026 — Revised KiCad Schematic
**Time Spent:** Started at 2:00 PM - Finished at 6:30 PM

### What I Did
- Reworked the schematic while keeping the Pico, front controls, `MP8859`, and `INA226` from the first draft. Changed the USB-C input block to request 15V with a `56kΩ` resistor on the `CH224K`, fixed the VBUS sense wiring, and added a `TPS259470L` eFuse set to roughly a 2.6A input limit.
- Redesigned the output enable circuit with a normally open relay and a hardware latch that needs an arm signal from the Pico. Added a `TLV3012BIDBVR` comparator to watch the 5V aux rail so the latch resets if that rail drops or if the `MP8859` throws a fault.
- Hooked up the `MP8859` output current-limit network (`R16` and `C22`) and changed the output capacitors to two `10µF` ceramics (`C13` and `C14`) plus a `100µF` bulk cap (`C26`).
- Moved the `INA226` voltage sense line to the output posts after the relay so it measures what's actually reaching the terminals.
- Updated the BOM to match the new parts.

### Challenges & Decisions
- **Output Enable Logic:** Kept the 5V aux rail check separate from the converter's ready status so the firmware has to read back the converter registers before sending the arm signal.
- **Finalizing Capacitor Footprints:** Left the footprint for `C26` blank for now until I pick the exact capacitor part, since the hole spacing depends on which one I buy.
- **USB-C Connector Rating:** Checked the datasheet and realized my old connector was only rated for 5V / 3A, so I swapped it for `USB4105-GF-A` to safely handle 15V.

### Next Steps
- Pick the exact part and footprint for `C26`, then start placing and routing the updated PCB and run DRC.

![PCB](/images/Draft%202/Schematic.png)

*Above is the picture of final redesigned Schematic *

---


## Session 6: December 18, 2026 — BOM Finalization, PCB Placement & Routing
**Time Spent:** Started at 6:30 PM - Finished at 11:00 PM

### What I Did
- Placed all 84 footprints on the `85mm × 65mm` board—USB-C at the back, Pico on the left, converter stages in the middle, and the shunt, `INA226`, and relay on the right, with the front controls along the front edge.
- Routed all four layers by hand, ending up with **766 track segments, 132 vias, and 0 unrouted connections**.
- Finished up the Rev 1 PCB layout.

### Challenges & Decisions
- **Choosing the PCB Stackup:** Stuck with four layers—a solid `GND` plane on `In1.Cu` and power distribution (`+3V3`, `VIN`, and `5V`) on `In2.Cu`.
- **INA226 Footprint:** The first footprint failed DRC because the pad gap was too tight for my rules (`0.15mm` vs `0.20mm`). Switched to TI's recommended `0.30mm × 1.45mm` land pattern and cleared all seven violations.
- **USB-C Connector Locating Holes:** Left two DRC warnings around the USB-C connector's locating holes (`0.194mm` from copper vs my `0.25mm` rule), since they match GCT's mechanical drawing and are only for non-conductive plastic pegs.
- **PCB Layout Direction:** Kept the USB-C port at the rear and controls at the front so the high-current paths stay short and easy to route.

### Next Steps
- Build the enclosure in Fusion 360 around the new PCB dimensions.
- Double-check all parts, board files, and CAD models before submitting.
- Once the parts come in, test the 15V PD negotiation, protection circuits, and output under load.

| ![PCB](/images/Draft%202/PCB-3D.png) | ![PCB](/images/Draft%202/PCB.png) |
| :--: | :--: |

*Above are the picture of final redesigned PCB *

---


## Session 7: December 18–19, 2026 — Fusion 360 Enclosure Design
**Time Spent:** Started at 11:00 PM - Finished at 2:30 AM

### What I Did
- Modeled a 3D-printed enclosure in Fusion 360 around the PCB STEP file, going with a console-style shape, a black body, an orange front face, an angled screen bezel, and a flat ledge for the controls.
- Lined up all cutouts and standoffs with the actual PCB: the four M3 mounting holes, encoder shaft and push travel, rear USB-C cutout, and internal part heights.
- Exported the full assembly as a STEP file along with individual STLs/3MFs for the base, cover, orange front trim, OLED carrier, and a small OLED window test gauge.

### Challenges & Decisions
- **One Knob Instead of Two:** Used a single Alps rotary encoder with a push switch—pressing toggles between voltage and current limit, and turning adjusts the value. The toggle switch only cuts off the output posts so the Pico and screen stay on while plugged in.
- **Choosing the Binding Posts:** Went with `Pomona 3760` binding posts since they take 4mm banana plugs, bare wire, and alligator clips.
- **OLED Mount Is Still Provisional:** Couldn't find an official mechanical drawing for the HiLetgo OLED board, so I modeled the mount off a generic reference and made a small window gauge to test print first.

### Next Steps
- Start writing the Pico firmware for the rotary encoder, `MP8859` I2C control, and `INA226` readings on the OLED.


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

## Session 11: December 19, 2026 - Pricing
**Time Spent:** An Hour Spread Throughout Multiple Days

### What I Did
- Emailed companies and checked their websites for actual price listings.
- Finalized the [BOM](bom.csv), made sure every row has a real price or an estimate behind it.
- Updated [README.md](README.md) with the new pricing.

### Challenges & Decisions
- **Communication:** PCBWay took a few emails back and forth to pin down exactly what the quote covered (assembly, through-hole parts, the Pico headers, import duty). Some vendors don't show shipping until checkout, so those rows are estimates from their shipping pages.

### Next Steps
- Buy, Build and Test


| ![code](/images/bom/01.png) | ![code](/images/bom/02.png) | ![code](/images/bom/03.png) | ![code](/images/bom/04.png) |
| :--: | :--: | :--: | :--: |
| ![code](/images/bom/05.png) | ![code](/images/bom/06.png) | ![code](/images/bom/07.png) | ![code](/images/bom/08.png) |
| ![code](/images/bom/09.png) | ![code](/images/bom/10.png) | ![code](/images/bom/11.png) | ![code](/images/bom/12.png) |
| ![code](/images/bom/13.png) | ![code](/images/bom/14.png) | ![code](/images/bom/15.png) | ![code](/images/bom/16.png) |
| ![code](/images/bom/17.png) | ![code](/images/bom/18.png) | ![code](/images/bom/19.png) | [Part Sheet from PCBWay](/images/bom/PCBWay-2026-12-25-One-Board.xls) |


*Above are pictures of the parts and receipts of the communication between me and PCBWay* 

---



## Software Used: 
- FreeCAD and Fusion (Fusion wasn't working for a bit so I used FreeCAD)
- Arduino IDE
- KiCAD
- VS Code

```
Quick Note: Additional definitions and specific (technical) terms were pulled from Google.
```
