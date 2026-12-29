# Smart EPS — LoRa-enabled electrical power distribution and telemetry
**Rev A · KiCad 10.0.8 · Original educational design for Vara Naga Raviteja**

This is a native, editable four-layer **low-voltage DC** PCB design. It is not a copy of the reference project. It distributes power from a regulated 12 V DC bench supply to three nominal output rails, protects each output with a hardware electronic fuse and transmits voltage/current/power/fault/temperature observations using an ESP32 and a LoRa transceiver. It is a CAD-verified prototype design, not a tested product.

## Open in KiCad on Windows
1. Extract the whole ZIP; do not separate its files or rename the project base name.
2. Open `06_LoRa_Smart_EPS.kicad_pro` in KiCad 10. The project symbol and footprint libraries are included and use relative KIPRJMOD paths. The other footprints are standard KiCad stock libraries.
3. Double-click the schematic, inspect each named block, and run Inspect → Electrical Rules Checker.
4. Open the PCB Editor and run Inspect → Design Rules Checker, with zone refill and schematic parity enabled.
5. Press Alt+3 for the 3D Viewer. The primary project uses stock KiCad model paths; install the KiCad 3D model package if necessary. If your KiCad installation lacks them, open `Preview/Smart_EPS_3D_Preview.kicad_pcb` and press Alt+3. That separate visualization copy includes simplified original 3D models, **not manufacturer-certified mechanical models**; don't edit or fabricate from the preview board.
6. Review the schematic and layer PDFs in Documentation; the front, top and back 3D renders are in Preview. Gerbers and drill files are in Fabrication, for review only until physical validation.

## Architecture
- 12 V regulated, isolated DC supply (3 A maximum supply rating). J1, F1 3 A fuse, series B560C reverse-polarity diode, input filter capacitors.
- Protected nominal 12 V pass-through (J2); 5 V buck module (J3); 3.3 V buck module (J4). Another independent TSR 2-2433 feeds always-on MCU/radio rail.
- TPS259620DDA eFuses provide programmable overcurrent limiting, soft start, overvoltage clamp and thermal latch-off. The input fuse and diode are separate protection elements. Outputs are always enabled by their source rail; firmware does not remotely switch them.
- Three INA226AIDGS current/voltage/power monitors, 20 mΩ 1 W shunts, separate I2C addresses 0x40, 0x41, 0x44. Monitor VBUS is load-side. Shunt layout uses separate sense traces from the resistor pad nets; production Kelvin accuracy must be reviewed/calibrated.
- ESP32-WROOM-32E, RFM95W-868S2 (SX127x family, substituted for SX1262 to use supported library footprint), UART flashing header, reset/boot buttons, OLED I2C header, NTC temperature divider, status LED, U.FL antenna connector.
- Four copper layers: F.Cu signal/power, In1.Cu ground, In2.Cu routing, B.Cu routing/ground, plus front/back ground zones. Approx. 131 x 97 mm bounding rectangle with RF antenna cutback, four mounting holes.
- User name on rear silkscreen. Output rails are electrically common-ground, NOT isolated.

## Design targets (not measured ratings)
| Channel | Load target | R_ILM | Typical programmed limit | OVCSEL |
|---|---:|---:|---:|---|
| J2 nominal 12 V | 1.0 A | 750 Ω | 1.215 A | Open, ~13.7 V |
| J3 nominal 5 V | 1.5 A | 499 Ω | 1.821 A | 400 kΩ to GND, ~5.7 V |
| J4 nominal 3.3 V | 0.8 A | 976 Ω | 0.936 A | GND, ~3.8 V |

TPS2596 nominal formula: I_LIM = 903/R_ILM + 0.0112 A. Limits are typical, verify tolerances and thermal response. J2 is unregulated pass-through: diode, eFuse and shunt cause voltage drop below 12 V; the other load connectors also see eFuse/shunt drops below their respective converter output nominal. The 5 V load target has been reduced from the original 2 A goal to give margin below the selected eFuse/module limit. 3.3 V is reduced to 0.8 A. Simultaneous loads, trace temperature and voltage regulation have not been measured. Main trace widths: 0.65 mm (planned power runs), 0.45 mm eFuse pad neckdowns and 0.20 mm signals/sense. Do not assume all full load targets can be used simultaneously at elevated temperature.

## Connector map (pin number, square pad = 1)
| Connector | Pin map |
|---|---|
| J1 | 1 +12 V input, 2 GND |
| J2 | 1 nominal 12 V, 2 GND |
| J3 | 1 nominal 5 V, 2 GND |
| J4 | 1 nominal 3.3 V, 2 GND |
| J5 | 1 GND, 2 ESP_TX, 3 ESP_RX, 4 3V3_AON |
| J6 | 1 GND, 2 3V3_AON, 3 SCL, 4 SDA |
| J7 | U.FL signal and GND; matched band antenna |

J5: use 3.3 V logic USB-UART, cross TX/RX, connect ground; normally leave its VCC disconnected and power the EPS from J1. Hold BOOT, pulse RESET, then release BOOT to flash firmware. J6 display must be 3.3 V compatible; no 5 V I2C. Use the correct orientation before plugging in connectors.

## ESP32 pins
| Function | GPIO |
|---|---:|
| I2C SDA / SCL | 21 / 22 |
| LoRa SCK / MISO / MOSI | 18 / 19 / 23 |
| LoRa NSS / RESET | 5 / 27 |
| LoRa DIO0 / DIO1 | 26 / 25 |
| eFuse fault 12 V / 5 V / 3.3 V (active low) | 36 / 35 / 39 |
| NTC ADC | 34 |
| Status LED | 32 |
| UART0 TX / RX | 1 / 3 |

## Validation performed
KiCad 10 CLI ERC: **0 errors, 0 warnings**. DRC: **0 violations, 0 missing connections, 0 schematic parity issues**. 74 board footprints (70 electrical + 4 mounting holes), 134 through vias, 957 track segments. Standard KiCad ignored-test defaults are shown explicitly in the reports; no custom DRC exclusions or suppression markers were added. Zone-fill and parity checks were run on the final editable board. Gerbers and separate plated/non-plated drill files were generated. 3D renders were checked visually. These checks do not validate electrical behavior, thermal capacity, RF impedance, or production tolerances.

## Critical prototype review before ordering or powering
- Regulated isolated 12 V DC ONLY; do not connect mains, automotive battery, solar array, high-energy storage, or a distribution line directly.
- Check purchasing part numbers, lead form, footprint/pinout and tolerances against manufacturer datasheets; passive BOM is a starting specification, not an approved vendor list. Match input and output capacitors to TSR module datasheet requirements including ESR, bias and allowable capacitance. Select actual fuse time-current curve and diode thermal design.
- Confirm board fabricator can produce the 0.15 mm clearance, 0.20 mm minimum thermal via drill, and smaller fine-pitch mask features; have them review stackup and solder-paste/thermal-via handling. Confirm total load, track currents, copper weight, connector ratings, shunt placement, and input diode/eFuse heat rise. Set RF trace impedance using actual stackup and antenna manufacturer guidance; 50 Ω impedance has NOT been verified. RF range and regulatory compliance are not verified; transmit only with suitable antenna and compliant channel, power and airtime settings.
- Review ESP32 strap and reset timing, I2C bus pullups, and power rails; check all controller pinouts. Confirm current sensing and protection under open-load, rated loads, overload, temperature and latch-off recovery. Use a current-limited isolated bench supply initially at low current, with no loads connected. Verify 3.3 V always-on rail, raw regulated rails, output rails and no short circuit. Increase load slowly while monitoring voltage/current and temperatures. Don't use the PCB if any part overheats or supply behaves unexpectedly. A hardware eFuse is not a safety-certified protective device.
- Compatible remote receiver: separate ESP32 dev board and RFM95W module connected via same SPI pins, 3.3 V power/GND and appropriate antenna. The package includes starter firmware for both ends; it has not been compiled, flashed or hardware tested. Remote output switching, encryption/authentication, cloud/phone dashboard, and a dedicated receiver PCB are not implemented. The OLED connector is hardware-ready; OLED firmware is not included.
- For a portfolio, label this project “PCB design / CAD verified; physical prototype pending” until tested. Do not imply fabrication, certification or measured performance.

## Reference datasheets
- TI TPS2596: https://www.ti.com/lit/ds/symlink/tps2596.pdf
- TI INA226: https://www.ti.com/lit/ds/symlink/ina226.pdf
- TRACO TSR 2: https://www.tracopower.com/sites/default/files/products/datasheets/tsr2_datasheet.pdf
- HopeRF RFM95W/96W/98W: https://www.hoperf.com/uploads/RFM96W-V2.0_1695351477.pdf
- Espressif ESP32-WROOM-32E: https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32e_esp32-wroom-32ue_datasheet_en.pdf

KiCad stock footprint derivatives, including the edge-specific ESP32 footprint with relocated silk pin-one marker, are included for use in this project; project-specific 3D preview models are simplified representations.
