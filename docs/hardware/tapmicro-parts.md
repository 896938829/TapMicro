# TapMicro Parts Selection

Source spec: `docs/superpowers/specs/2026-07-06-tapmicro-pcb-test-board-design.md`

## Selected Parts

| Ref | Function | Part | Package | Symbol | Footprint | Datasheet | Low-power / layout note | Selection / verification status |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| U1 | MCU module | ESP32-C3-MINI-1-N4 or ESP32-C3-MINI-1-H4 | ESP32-C3-MINI-1 module | tapmicro:ESP32-C3-MINI-1 | tapmicro:ESP32-C3-MINI-1_Test | https://www.espressif.com/sites/default/files/documentation/esp32-c3-mini-1_datasheet_en.pdf | Use antenna keepout from Espressif module guide. | Project symbol has explicit 53-pin module pinout. Project footprint is a conservative test placeholder and must be checked against the Espressif land pattern and antenna keepout before layout release. Exact N4 or H4 ordering variant still to be chosen. |
| U2 | Charger / PMIC | BQ25155YFPR | 20-DSBGA | tapmicro:BQ25155YFPR | tapmicro:BQ25155YFPR_20-DSBGA | https://www.ti.com/lit/ds/symlink/bq25155.pdf | Reflow assembly required; configure safe low-current default. | Project symbol and footprint created from TI datasheet pin table and YFP package drawing: 20 balls, 0.4 mm pitch, 2.0 x 1.6 mm body. Active-low pins use KiCad `~{...}` notation. |
| U3 | 3.0 V LDO | TPS7A2601DRVR | 6-WSON 2x2 | tapmicro:TPS7A2601DRVR | tapmicro:TPS7A2601DRVR_6-WSON-2x2mm | https://www.ti.com/lit/ds/symlink/tps7a26.pdf | Adjustable 3.0 V; include feedback-divider leakage in sleep-current budget. | Project symbol includes pins 1-6 and exposed pad 7. Project footprint follows TI DRV package land pattern dimensions for 2 x 2 mm WSON with exposed pad. |
| U4 | Battery protector | BQ29700DSER | 6-WSON 1.5x1.5 | tapmicro:BQ29700DSER | tapmicro:BQ29700DSER_6-WSON-1.5x1.5mm | https://www.ti.com/lit/gpn/BQ2970 | Use datasheet application circuit with external dual NMOS. | Project symbol and footprint created from TI DSE package pin table and 1.5 x 1.5 mm WSON land pattern. |
| Q1 | Battery protection dual FET | FS8205A-compatible dual NMOS | SOP-8 or exact selected vendor package | tapmicro:FS8205A_Dual_NMOS | tapmicro:FS8205A_SOIC-8_3.9x4.9mm_P1.27mm_Test | Vendor datasheet to be recorded when the exact dual NMOS is chosen | Confirm common-drain topology matches BQ29700 circuit. | Generic project symbol/footprint added for schematic development. Exact vendor, pinout, and package must be verified before production layout. |
| J1 | USB-C receptacle | USB-C USB 2.0 UFP connector | Exact connector package to be chosen | tapmicro:USB_C_Receptacle_USB2_UFP | tapmicro:USB_C_Receptacle_USB2_16P_Test | Connector datasheet to be recorded when the exact receptacle is chosen | CC1/CC2 each use 5.1 kohm Rd. | Generic 16-signal USB-C UFP project symbol/footprint added so schematic capture can proceed. Exact connector footprint must be replaced or verified against the selected connector drawing. |
| J2 | LiPo connector | JST-PH 2-pin | Exact orientation to be chosen | tapmicro:JST_PH_2Pin | tapmicro:JST_PH_1x02_P2.00mm_Test | Connector datasheet to be recorded when the exact LiPo connector is chosen | Silkscreen polarity clearly. | Generic 2.00 mm JST-PH-style project symbol/footprint added. Orientation and polarity must be checked against the selected connector. |
| BT1 | Rechargeable coin holder | LIR2032-compatible holder | Exact 20 mm holder package to be chosen | tapmicro:LIR2032_Holder | tapmicro:LIR2032_Holder_20mm_Test | Holder datasheet to be recorded when the exact LIR2032 holder is chosen | Keep holder metal outside ESP32 antenna keepout. | Generic 20 mm holder project symbol/footprint added for placement planning. Exact holder drawing and ESP32 antenna clearance remain required before production layout. |
| SW1-SW6 | Media buttons | Tactile switches | Exact switch package to be chosen | tapmicro:Tactile_Switch | tapmicro:SW_Tactile_2Pin_6x3mm_Test | Switch datasheet to be recorded when the exact tactile switch is chosen | One GPIO per button, active low. | Generic 2-pin tactile switch project symbol/footprint added. Exact switch footprint and actuator orientation must be verified once the switch is selected. |

## Library Verification Notes

- `tapmicro:BQ25155YFPR` has 20 explicit pins matching the TI YFP ball names. `SDA` and `SCL` are named exactly for I2C, active-low pins use KiCad `~{...}` notation, and no hidden power pins are used.
- `tapmicro:TPS7A2601DRVR` has the six DRV package pins plus exposed pad 7 for footprint mapping. Power pins are explicit; no hidden power pins are used.
- `tapmicro:BQ29700DSER` has six explicit DSE package pins. Power pins are explicit; no hidden power pins are used.
- `tapmicro:ESP32-C3-MINI-1` has 53 explicit module pins from the Espressif datasheet. Power and ground pins are explicit; no hidden power pins are used.
- The BQ25155, TPS7A2601, and BQ29700 footprints were checked against the linked TI package drawings for pad count, pitch, body outline, pin-1 marking, and courtyard clearance.
- The ESP32 module, USB-C receptacle, JST-PH connector, LIR2032 holder, tactile switch, and FS8205A-compatible FET footprints are project-local placeholders where no exact purchasable part drawing is selected yet. Treat them as schematic/placement aids until a vendor package drawing is chosen and verified.

## Power Schematic Configuration

- USB-C power input uses `J1`, `R_CC1 = 5.1k`, `R_CC2 = 5.1k`, `D_VBUS` TVS, and `C_IN = 10uF, 10V` on `VBUS`.
- Battery inputs use `J2` and `BT1`; install or connect only one battery source at a time. Positives join at `BAT_RAW`.
- Battery protection uses `U4` BQ29700DSER and `Q1` FS8205A-compatible dual NMOS in a low-side protector topology. `GND_BAT` is the raw cell negative, board `GND` is the protected return, and `R_BAT_PROT = 0R / net-tie` separates `BAT_RAW` from PMIC-side `BAT_PROT` for review and measurement.
- Q1 gate/source mapping follows the local `FS8205A_Dual_NMOS` symbol as a generic common-drain pair: `S1 = GND_BAT`, `G1 = BQ_DOUT`, `D1/D2 = BAT_FET_DRAIN`, `S2 = GND`, and `G2 = BQ_COUT`. Confirm this mapping against the selected dual-FET package before layout release.
- BQ29700 external parts currently shown: `R_BQ_BAT = 330R`, `C_BQ_BAT = 0.1uF`, and `R_VMINUS = 2.2k`. Confirm exact values against the selected BQ29700 and FET vendor application notes before PCB release.
- PMIC wiring uses `U2` BQ25155YFPR with `IN = VBUS`, `BAT = BAT_PROT`, `PMID = SYS`, `VIO = VDD_3V0`, `SDA = I2C_SDA`, `SCL = I2C_SCL`, and `~{INT}` exposed as `PMIC_INT_N`.
- PMIC control defaults shown: `~{CE}` pulled low with `R_CE_PD = 100k`, `~{MR}` and `~{LP}` pulled up to `PMIC_VDD` with 100k, and `~{PG}` / `~{INT}` pulled up to `VDD_3V0` with 100k.
- PMIC low-power control path: `PMIC_LP_N` is pulled up for normal operation and remains available as a named control/test net; ship-mode and charger state control are expected through the BQ25155 I2C command path.
- PMIC charge-current policy: target startup charge current is at or below 20 mA. The schematic does not invent a resistor-set charge-current path for BQ25155; validate the exact orderable part default/NVM and register behavior before PCB release.
- TS policy: `PMIC_TS` is routed to an actual battery-area thermistor footprint `RT_BAT = 10k NTC` with `R_TS_PAR = 10k`, rather than pretending a fixed-safe no-thermistor network is universally valid.
- I2C pull-ups `R_I2C_SDA` and `R_I2C_SCL` are 47k to `VDD_3V0`, upstream of `R_I_ESP32`, so they are outside ESP32-only current measurement.
- Whole-system current link: `R_I_SYS = 0R / I_SYS` sits between `SYS` and `LDO_IN`.
- ESP32 current link: `R_I_ESP32 = 0R / I_ESP32` sits between `VDD_3V0` and `ESP32_VDD`.
- LDO input/output caps shown: `C_LDO_IN = 1uF`, `C_LDO_OUT = 2.2uF`, plus optional `C_VDD_BULK22 = 22uF` and `C_VDD_BULK47 = 47uF` footprints on `VDD_3V0`.
- TPS7A2601 adjustable divider is preliminary pending final datasheet and tolerance review: `R_LDO_TOP = 1.43M`, `R_LDO_BOT = 1.00M`, using `VOUT = 1.24 V * (1 + R_TOP / R_BOT) = 3.013 V`. Divider current is approximately `3.013 V / 2.43M = 1.24 uA`.
