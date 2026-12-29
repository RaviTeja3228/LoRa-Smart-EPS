# LoRa Smart EPS — Electrical Power Distribution and Monitoring PCB

**Rev A | 4-layer PCB | KiCad 10 | CAD-verified educational prototype**

Portfolio project by **Vara Naga Raviteja**, B.Tech Electrical \& Electronics Engineering. The original CAD design was created with AI assistance; Ravi Teja opened and inspected the project in KiCad, verified the manufacturing files, and captured the included workflow screenshots.

> \\\*\\\*Status:\\\*\\\* Editable schematic and routed PCB checked with KiCad ERC and DRC. Physical prototype, firmware execution, RF impedance, thermal performance and operating limits have not been validated. Not approved for fabrication or installation.

!\[Smart EPS illustrative populated 3D view](Preview/Smart\_EPS\_3D\_Front.png)

*Illustrative KiCad 3D render with simplified local component models. It is not a photograph of manufactured hardware.*

## Project objective

Design a low-voltage DC power distribution board that provides three nominal output rails with hardware protection, monitors voltage and current per rail, and makes the measurements available to an ESP32 for planned LoRa telemetry.

## Architecture

```text
Regulated isolated 12 V DC input
        |
  Fuse / reverse-polarity protection
        |
        +-- Protected pass-through --> eFuse + INA226 --> nominal 12 V
        +-- 5 V buck converter -----> eFuse + INA226 --> nominal 5 V
        +-- 3.3 V buck converter ---> eFuse + INA226 --> nominal 3.3 V
        |
        +-- Always-on 3.3 V --> ESP32 + RFM95W LoRa
                                  |
                         I2C monitors, NTC, UART, OLED header
```

## Design targets (not measured ratings)

|Item|Description|
|-|-|
|J1 input|Regulated isolated 12 V DC, 3 A supply rating|
|J2 output|Nominal 12 V, 1 A target|
|J3 output|Nominal 5 V, 1.5 A target|
|J4 output|Nominal 3.3 V, 0.8 A target|
|Microcontroller|ESP32-WROOM-32E|
|Radio|RFM95W-868S2, SPI interface and U.FL connector|
|Protection|3 × TPS259620 eFuses; main fuse and reverse-polarity diode|
|Monitoring|3 × INA226; board temperature via NTC|
|Interfaces|UART programming, I2C OLED header|
|PCB|4 copper layers; approx. 131 × 97 mm bounding rectangle|
|Assembly|70 electrical components, four mounting holes|

The 12 V channel is a pass-through with voltage drop, not a regulated 12 V output. The other two output rails also have protection and shunt voltage drops. Loads share a common ground. See [Design notes and safety/validation checklist](Documentation/Design_Notes.md) for the detailed architecture, connector pinouts, limits, datasheets and design assumptions.

## PCB verification

Re-checked the uploaded editable archive with KiCad 10.0.8:

|Test|Result|
|-|-:|
|ERC errors / warnings|0 / 0|
|DRC violations|0|
|Missing connections, zones refilled|0|
|Schematic-to-PCB parity issues|0|

* [ERC report](Documentation/ERC_Report.txt)
* [DRC report](Documentation/DRC_Report.txt)
* [Schematic PDF](Documentation/Schematic.pdf)
* [Copper layer PDF](Documentation/PCB_Layers.pdf)
* [Bill of Materials](Documentation/BOM.csv)

These design-rule checks are not functional safety or hardware validation. Standard ignored checks appear in the reports; no custom suppression was added during organization.

## Screenshots

!\[Schematic editor screenshot](Screenshots/01\_Schematic.png)

!\[PCB layout screenshot](Screenshots/02\_PCB\_Layout\_Filled\_Zones.png)

!\[Front 3D view on laptop](Screenshots/04\_3D\_Front.png)

!\[Back 3D view on laptop](Screenshots/05\_3D\_Back.png)

[All original user screenshots and capture notes](Screenshots/README.md) (eight images, renamed by content). Screenshots come from a local working session and do not necessarily represent the exact archived source revision. For the supplied CAD source, see the editable PCB and the Preview folder.

## Repository structure

```text
06\\\_LoRa\\\_Smart\\\_EPS/
├── 06\\\_LoRa\\\_Smart\\\_EPS.kicad\\\_pro
├── 06\\\_LoRa\\\_Smart\\\_EPS.kicad\\\_sch
├── 06\\\_LoRa\\\_Smart\\\_EPS.kicad\\\_pcb
├── SmartEPS.kicad\\\_sym
├── SmartEPS.pretty/
├── sym-lib-table
├── fp-lib-table
├── Documentation/   # PDF, BOM, netlist, design notes, verification
├── Fabrication/     # Gerber layers, job file, PTH/NPTH drill files
├── Firmware/        # Untested Arduino transmitter/receiver starters
├── Preview/         # Render images, optional preview PCB and models
├── Screenshots/     # User-captured workflow screenshots
├── .gitignore
└── README.md
```

## Open the project

1. Extract the entire project folder without renaming or separating its main KiCad files.
2. Open `06\\\_LoRa\\\_Smart\\\_EPS.kicad\\\_pro` in KiCad 10.
3. Open the schematic, then run ERC. Open the PCB, press B to refill zones, and run DRC with schematic parity enabled.
4. Press Alt+3 to see the 3D view. If the installed standard KiCad 3D models are missing, the separate Preview board provides simplified local models. Do not edit or fabricate from that preview copy.
5. The [Fabrication](Fabrication/) folder contains one original Gerber file per layer, separate drill files and job/report metadata. Re-export from your final saved board if you make any changes.

## Revision and hardware limitations

* The supplied project archive contains the original Rev A design, including its original rear silkscreen text. Later local lettering changes visible in supplied screenshots are not present in the archive. Keep your latest local source backed up; do not overwrite it with this archived copy.
* Physical test results, measured output ratings and RF range are not available. Verify actual stackup, trace currents, thermal performance, footprints and RF impedance before ordering.
* The starter firmware is Both transmitter and receiver firmware sketches have been successfully compiled. Physical hardware testing and LoRa communication verification are pending. and untested; RF is disabled by default. A separate ESP32 receiver plus LoRa module is required. Remote output switching, authentication and a dedicated receiver PCB are not implemented.
* Use regulated isolated low-voltage DC only, not mains or distribution lines. Review and test with a current-limited supply before connecting loads.
* No hardware fabrication, certification, or experimental performance is claimed.

For a technical discussion, read [the detailed design notes](Documentation/Design_Notes.md) and [firmware instructions](Firmware/README.md).



## Firmware Compilation Verification

Both ESP32 transmitter and receiver firmware sketches have been successfully compiled using Arduino IDE.

### Development Environment

- Arduino IDE: 2.3.10
- Board: ESP32 Dev Module
- ESP32 Arduino Core: 3.2.0
- LoRa Library: 0.8.0 by Sandeep Mistry
- Programming Language: Embedded C/C++

### Compilation Results

| Parameter | Transmitter | Receiver |
|---|---:|---:|
| Program Storage | 333650 bytes (25%) | 302090 bytes (23%) |
| Global Variable Memory | 22124 bytes (6%) | 20644 bytes (6%) |
| Compilation Errors | 0 | 0 |
| Compilation Status | PASSED | PASSED |

### Transmitter Compilation

![Transmitter Compilation](Screenshots/09_Transmitter_Compilation.png)

### Receiver Compilation

![Receiver Compilation](Screenshots/10_Receiver_Compilation.png)

**Validation Status:** Both programs are compilation-verified. RF is disabled by default. Physical hardware operation and wireless communication testing are pending.