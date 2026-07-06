# TapMicro Hardware Review

## Schematic Review

- [ ] ESP32-C3-MINI-1 power pins have local 10 uF and 0.1 uF decoupling.
- [ ] USB_D- is on GPIO18 and USB_D+ is on GPIO19.
- [ ] GPIO9 is reserved for BOOT / download-mode access.
- [ ] Six media buttons are independent active-low GPIO inputs.
- [ ] No ESP32 ADC battery divider is present.
- [ ] I_SYS and I_ESP32 current links are present.
- [ ] PMIC I2C, INT, and status pins are connected or test-pointed.

## PCB Review

- [ ] Board outline is about 50 x 35 mm.
- [ ] Board is 4 layers with L2 as continuous GND.
- [ ] ESP32 antenna faces board edge.
- [ ] Antenna keepout contains no copper, traces, components, or battery metal.
- [ ] USB ESD is close to USB-C connector.
- [ ] Measurement links are accessible.
- [ ] Button labels are visible on silkscreen.

## Required Net Names

| Net | Meaning |
| --- | --- |
| VBUS | USB-C 5 V input after connector protection. |
| BAT_RAW | Physical battery positive before protection. |
| BAT_PROT | Protected battery positive feeding PMIC BAT. |
| SYS | PMIC system output before I_SYS current link. |
| LDO_IN | LDO input after I_SYS link. |
| VDD_3V0 | Regulated 3.0 V system rail. |
| ESP32_VDD | ESP32 module rail after I_ESP32 current link. |
| USB_D- | ESP32 native USB D- on GPIO18. |
| USB_D+ | ESP32 native USB D+ on GPIO19. |
| I2C_SDA | PMIC I2C data. |
| I2C_SCL | PMIC I2C clock. |
| PLAY_PAUSE | Active-low play/pause button. |
| PREV | Active-low previous-track button. |
| NEXT | Active-low next-track button. |
| VOL_UP | Active-low volume-up button. |
| VOL_DOWN | Active-low volume-down button. |
| PAIR_WAKE | Active-low pair/wake/function button. |

## Power Schematic Checks

- [ ] CC1 and CC2 each have 5.1 kohm Rd to GND.
- [ ] VBUS does not feed an ESP32 GPIO.
- [ ] BAT_RAW passes through BQ29700-class protection before PMIC BAT.
- [ ] PMIC default charge current is at or below the selected LIR cell limit.
- [ ] I_SYS opens the load between PMIC SYS and LDO input.
- [ ] I_ESP32 opens the load between VDD_3V0 and ESP32_VDD.
- [ ] VDD_3V0 is nominal 3.0 V.
- [ ] No ESP32 ADC battery divider is present.

## Power Schematic Notes

- Task 4 adds the ESP32-C3-MINI-1 module, native USB data path, EN/BOOT access, UART debug test points, PMIC control/status test points, and disconnectable MCU debug LED.
- `J1` D+/D- pins are now connected to the ESP32 native USB path through 22 ohm series resistors; SBU pins remain no-connect.
- `U4` and `Q1` are drawn as a low-side lithium protector. `GND_BAT` is raw cell negative; board `GND` is the protected return.
- Q1 uses the local generic common-drain dual-NMOS mapping `S1 = GND_BAT`, `G1 = BQ_DOUT`, `S2 = GND`, `G2 = BQ_COUT`, and `D1/D2 = BAT_FET_DRAIN`.
- `R_BAT_PROT` is a 0R/net-tie positive rail link between `BAT_RAW` and `BAT_PROT` so PMIC BAT uses the protected-side net name while the protector opens the return path.
- `TP_VBUS` provides USB input rail test access.
- `D_DEBUG_LED` is supplied from `ESP32_VDD` through `R_DEBUG_LED` and disconnected from GPIO2 by removing `R_LED_DISCONNECT`.
- GPIO2 debug LED use is subject to ESP32-C3 strapping/default-state review before PCB release.
- Final PCB silkscreen should state one battery source is installed or connected at a time.
- BQ25155 startup charge current must be validated against the exact BQ25155 default/NVM settings and the selected LIR cell data before PCB release.
- KiCad 10.0.4 native ERC has been run; see `circuit_test/tapmicro-erc.rpt` and the ERC section below.

## ESP32 / USB Schematic Checks

- [ ] GPIO18 is USB_D-.
- [ ] GPIO19 is USB_D+.
- [ ] USB_D- and USB_D+ each include 22 ohm series resistance.
- [ ] USB data ESD is present.
- [ ] No USB-UART bridge is present.
- [ ] GPIO20 and GPIO21 are UART test points only.
- [ ] EN and GPIO9/BOOT are test-pointed.
- [ ] I2C pull-ups connect to VDD_3V0.
- [ ] Debug LED can be disconnected.

## Button and LED Schematic Notes

- Task 5 adds six independent active-low buttons on GPIO0, GPIO1, GPIO3, GPIO4, GPIO5, and GPIO6. GPIO9 remains reserved for BOOT and is not used as a media key.
- Button pull-ups are expected to be ESP32 internal pull-ups; no external button pull-up network is added.
- Button ESD parts are preliminary low-leakage selections with DNP allowed for leakage characterization until exact ESD part numbers are selected.
- `D_CHG_LED` is a USB/PMIC PG visual indicator powered from `VBUS` through `R_CHG_LED`; actual charge status remains verified through BQ25155 I2C and interrupt/status behavior.

## Button and LED Schematic Checks

- [ ] PLAY_PAUSE uses GPIO0 and is active low.
- [ ] PREV uses GPIO1 and is active low.
- [ ] NEXT uses GPIO3 and is active low.
- [ ] VOL_UP uses GPIO4 and is active low.
- [ ] VOL_DOWN uses GPIO5 and is active low.
- [ ] PAIR_WAKE uses GPIO6 and is active low.
- [ ] Every button has a series resistor.
- [ ] Every button has a low-leakage ESD footprint or an explicit no-populate leakage note.
- [ ] No ADC key ladder exists.
- [ ] No key matrix exists.
- [ ] Charge LED does not create unwanted battery-only sleep current.

## ERC Warnings Accepted Before Layout

KiCad 10.0.4 native ERC has been run and reports 0 errors. The remaining warnings are accepted for layout import because the exported BOM and netlist contain all expected symbols and no `Pad??` nets.

| Ref / net | Warning | Reason accepted |
| --- | --- | --- |
| Standard R/C/LED/TVS/TestPoint symbols | `lib_symbol_mismatch` warnings | The schematic embeds minimal standard-symbol caches generated before KiCad 10.0.4 was installed. Source-library symbols remain available, and the warning does not change footprints or nets. |
| Several standard and custom symbol pins | `endpoint_off_grid` warnings | Existing schematic geometry uses millimeter positions such as 26.03 mm and 72.22 mm to align labels to generated pin locations. Native netlist export verifies no dangling labels or unconnected pins remain. |
| `LDO_PG` | `isolated_pin_label` warning | The LDO power-good label is intentionally left as a single-pin status label for possible future routing/test access and does not affect the current placement netlist. |

## BOM and Annotation Checks

- [ ] All placed symbols have stable Reference, Value, and instances entries.
- [ ] All in-BOM/on-board symbols have explicit footprints.
- [ ] Test points have references and PCB test-pad footprints.
- [ ] `circuit_test/tapmicro-bom.csv` was generated from placed schematic symbols.
- [ ] DNP entries are marked in the BOM.
- [ ] KiCad-native ERC and KiCad BOM export are rerun and compared before PCB release.

## PCB Setup Checks

- [ ] PCB has 4 copper layers.
- [ ] Stackup copper plus dielectric thickness totals 1.60 mm, matching general board thickness.
- [ ] Board outline is about 50 x 35 mm.
- [ ] USB-C is at a board edge.
- [ ] ESP32 antenna can face a board edge with keepout preserved.
- [ ] USB_D- and USB_D+ are in USB_FS net class.
- [ ] VBUS, BAT_RAW, BAT_PROT, SYS, LDO_IN, VDD_3V0, and ESP32_VDD are in Power net class.

KiCad 10.0.4 native PCB DRC has been run after scripted footprint import and placement. The board contains 90 placed footprints, a 50 x 35 mm outline, four copper layers, USB-C edge placement, function labels, and four ESP32 antenna rule areas named `ESP32_ANT_KEEPOUT_*`.

## Placement Checks

- [x] ESP32 antenna keepout is drawn and unobstructed by placed components.
- [x] USB ESD is near USB-C connector.
- [x] PMIC and LDO decoupling capacitors are near their functional area for placement review.
- [x] I_SYS and I_ESP32 links are probe-accessible.
- [x] Six button labels are visible.
- [x] Coin-cell holder metal does not enter the ESP32 antenna keepout.

## DRC Placement Notes

KiCad 10.0.4 native PCB DRC reports no `shorting_items` and no antenna keepout / `items_not_allowed` violations. Remaining DRC findings are accepted for Task 8 placement review only:

| Category | Count | Placement-stage status |
| --- | ---: | --- |
| `unconnected_items` | 189 | Expected before routing. |
| `clearance` | 34 | Limited to fine-pitch package land patterns: BQ25155 0.4 mm DSBGA pads and TPS7A2601 WSON exposed-pad clearance. Recheck package-specific DRC rules / pad geometry before final routing release. |
| `courtyards_overlap` | 57 | Placement-stage courtyard congestion, dominated by the engineering-test board density and optional/battery-area footprints. Resolve or document with exact mechanical parts before fabrication. |
| `silk_over_copper` / `silk_overlap` | 45 / 33 | Silkscreen cleanup remains for routing/fabrication output. |
| `net_conflict` | 20 | Footprints include unused NC/reserved pads not represented on the simplified schematic symbols for J1, U1, U2, and U4. No connected-net mismatch remains. |
