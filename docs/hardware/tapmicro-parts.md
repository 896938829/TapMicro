# TapMicro Parts Selection

Source spec: `docs/superpowers/specs/2026-07-06-tapmicro-pcb-test-board-design.md`

## Selected Parts

| Ref | Function | Part | Package | Footprint | Datasheet | Low-power / layout note |
| --- | --- | --- | --- | --- | --- | --- |
| U1 | MCU module | ESP32-C3-MINI-1-N4 or ESP32-C3-MINI-1-H4 | ESP32-C3-MINI-1 module | KiCad or project module footprint | https://www.espressif.com/sites/default/files/documentation/esp32-c3-mini-1_datasheet_en.pdf | Use antenna keepout from Espressif module guide. |
| U2 | Charger / PMIC | BQ25155YFPR | 20-DSBGA | Project footprint verified from TI package drawing | https://www.ti.com/lit/ds/symlink/bq25155.pdf | Reflow assembly required; configure safe low-current default. |
| U3 | 3.0 V LDO | TPS7A2601DRVR | 6-WSON 2x2 | KiCad WSON-6 2x2 or project footprint verified from TI package drawing | https://www.ti.com/lit/ds/symlink/tps7a26.pdf | Adjustable 3.0 V; include feedback-divider leakage in sleep-current budget. |
| U4 | Battery protector | BQ29700DSER | 6-WSON 1.5x1.5 | KiCad WSON-6 1.5x1.5 or project footprint verified from TI package drawing | https://www.ti.com/lit/gpn/BQ2970 | Use datasheet application circuit with external dual NMOS. |
| Q1 | Battery protection dual FET | FS8205A-compatible dual NMOS | SOP-8 | Package_SO:SOIC-8_3.9x4.9mm_P1.27mm or matching selected package | Selected vendor datasheet | Confirm common-drain topology matches BQ29700 circuit. |
| J1 | USB-C receptacle | USB-C USB 2.0 UFP connector | Vendor-specific | KiCad or project connector footprint | Selected vendor datasheet | CC1/CC2 each use 5.1 kohm Rd. |
| J2 | LiPo connector | JST-PH 2-pin | 2-pin connector | KiCad JST-PH footprint matching orientation | Selected vendor datasheet | Silkscreen polarity clearly. |
| BT1 | Rechargeable coin holder | LIR2032-compatible holder | 20 mm holder | KiCad or project holder footprint | Selected vendor datasheet | Keep holder metal outside ESP32 antenna keepout. |
| SW1-SW6 | Media buttons | Tactile switches | Selected switch package | Matching KiCad switch footprint | Selected vendor datasheet | One GPIO per button, active low. |
