# TapMicro PCB Test Board Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build the KiCad hardware design for the ESP32-C3-MINI-1 BLE HID low-power test board approved in `docs/superpowers/specs/2026-07-06-tapmicro-pcb-test-board-design.md`.

**Architecture:** The board uses USB-C native ESP32-C3 USB Serial/JTAG, a low-power I2C power-path charger / PMIC, board-level single-cell lithium protection, a separate 3.0 V low-Iq LDO for the ESP32 rail, six independent media buttons, and separate whole-board / ESP32 current measurement links. Implementation is split into schematic capture, part documentation, ERC/BOM review, 4-layer PCB placement/routing, DRC/fabrication outputs, and hardware validation documentation.

**Tech Stack:** KiCad 10 project files, local KiCad project symbol/footprint libraries, Markdown hardware documentation, Git.

---

## Scope

This plan covers hardware only:

- KiCad schematic implementation.
- KiCad PCB stackup, placement, routing, and DRC cleanup.
- Hardware BOM / parts-selection documentation.
- Hardware validation checklist.

This plan does not implement BLE HID firmware. Firmware should be planned separately after the hardware schematic is stable enough to lock GPIO assignments.

At plan creation time, the KiCad project exists under `circuit_test/` and is not yet tracked by Git. Use `circuit_test/` as the hardware project path unless the user explicitly asks to rename it.

## File Structure

- `circuit_test/tapmicro.kicad_pro`: KiCad project settings, net classes, text variables, and board setup references.
- `circuit_test/tapmicro.kicad_sch`: Root schematic containing the full test-board design or hierarchical sheets embedded by KiCad.
- `circuit_test/tapmicro.kicad_pcb`: 4-layer PCB, board outline, footprints, placement, routing, keepouts, DRC settings, and silkscreen.
- `circuit_test/sym-lib-table`: Project symbol library table pointing to local project symbols.
- `circuit_test/fp-lib-table`: Project footprint library table pointing to local project footprints.
- `circuit_test/tapmicro.kicad_sym`: Local symbol library for parts missing from KiCad standard libraries.
- `circuit_test/tapmicro.pretty/`: Local footprint library for package-specific footprints missing from KiCad standard libraries.
- `docs/hardware/tapmicro-parts.md`: Human-readable parts-selection record with datasheet links, package names, footprint source, and low-power notes.
- `docs/hardware/tapmicro-validation.md`: Bring-up and power-measurement checklist used after board assembly.
- `docs/hardware/tapmicro-review.md`: Schematic and PCB review notes before fabrication.

## Verification Notes

`kicad-cli` is not on PATH at plan-writing time. Use KiCad GUI ERC/DRC as the primary check. If a later environment has KiCad CLI installed, run the CLI commands shown in the tasks and save the reports.

Use these text checks throughout:

```powershell
git status --short
rg -n "T[B]D|T[O]DO|FIX[M]E|place[Hh]older|ma[y]be|implement\s+later" docs circuit_test
rg -n "USB_D-|USB_D\\+|I_SYS|I_ESP32|VDD_3V0|ESP32_VDD|PAIR_WAKE" circuit_test docs
```

Expected:

- `git status --short` shows only files intended for the current task.
- The red-flag scan prints no matches.
- The net-name scan shows the expected schematic, PCB, and documentation references after the related tasks are complete.

## Baseline Parts

Use these as the first implementation targets:

| Function | Baseline part | Notes |
| --- | --- | --- |
| MCU module | ESP32-C3-MINI-1-N4 or ESP32-C3-MINI-1-H4 | Use the exact variant available for assembly. Preserve ESP32-C3-MINI-1 pinout and antenna keepout. |
| Charger / PMIC | TI BQ25155YFPR | 20-DSBGA, I2C, power path, ADC/status capability, low-power modes. Requires reflow assembly. |
| PMIC backup candidate | TI BQ25180 | Lighter I2C power-path charger option when BQ25155 assembly or availability blocks progress. |
| 3.0 V LDO | TI TPS7A2601DRVR | Adjustable 500 mA WSON-6 LDO. Set feedback divider for 3.0 V and account for divider leakage. |
| Battery protector | TI BQ29700DSER | Single-cell Li-ion/Li-polymer protector, 6-WSON. Use datasheet application circuit. |
| Battery FETs | FS8205A-compatible dual NMOS, SOP-8 | Use a common-drain dual NMOS compatible with the selected protection IC circuit and expected current. |
| USB-C connector | USB-C 16-pin receptacle, USB 2.0 only | Choose a KiCad standard footprint or project footprint that matches the purchasable connector. |
| LiPo connector | JST-PH 2-pin horizontal or vertical | Match the intended small LiPo cable polarity and clearly label polarity on silkscreen. |
| Coin-cell holder | LIR2032-compatible 20 mm rechargeable coin-cell holder | Confirm holder metal does not violate ESP32 antenna keepout. |
| Buttons | 6 x tactile switch | Use a common footprint, such as 6 x 6 mm or smaller side-actuated switch according to board ergonomics. |
| USB data ESD | Low-capacitance USB ESD array | Leakage and capacitance must be compatible with low-power sleep and USB 2.0 full-speed. |
| Button ESD | Low-leakage single-line ESD footprints | Populate after leakage review; leave no-populate option if leakage dominates sleep current. |

Record replacements in `docs/hardware/tapmicro-parts.md` before changing the schematic.

---

### Task 1: Project Library and Documentation Skeleton

**Files:**
- Create: `circuit_test/sym-lib-table`
- Create: `circuit_test/fp-lib-table`
- Create: `circuit_test/tapmicro.kicad_sym`
- Create: `circuit_test/tapmicro.pretty/README.md`
- Create: `docs/hardware/tapmicro-parts.md`
- Create: `docs/hardware/tapmicro-validation.md`
- Create: `docs/hardware/tapmicro-review.md`
- Modify: `circuit_test/tapmicro.kicad_pro`

- [ ] **Step 1: Create hardware docs directory**

Run:

```powershell
New-Item -ItemType Directory -Force -Path docs\hardware
New-Item -ItemType Directory -Force -Path circuit_test\tapmicro.pretty
```

Expected: PowerShell prints both directories or reports they already exist.

- [ ] **Step 2: Add project library table files**

Create `circuit_test/sym-lib-table` with:

```scheme
(sym_lib_table
  (lib (name "tapmicro")(type "KiCad")(uri "${KIPRJMOD}/tapmicro.kicad_sym")(options "")(descr "TapMicro project symbols"))
)
```

Create `circuit_test/fp-lib-table` with:

```scheme
(fp_lib_table
  (lib (name "tapmicro")(type "KiCad")(uri "${KIPRJMOD}/tapmicro.pretty")(options "")(descr "TapMicro project footprints"))
)
```

- [ ] **Step 3: Create local library files through KiCad**

Open `circuit_test/tapmicro.kicad_pro` in KiCad. Use Symbol Editor to create `tapmicro.kicad_sym` as an empty project symbol library. Use Footprint Editor to ensure `tapmicro.pretty/` is visible as a project footprint library.

Expected:

- KiCad opens without library-table errors.
- `circuit_test/tapmicro.kicad_sym` exists.
- `circuit_test/tapmicro.pretty/README.md` can be added without interfering with KiCad footprints.

- [ ] **Step 4: Add footprint README**

Create `circuit_test/tapmicro.pretty/README.md` with:

```markdown
# TapMicro Project Footprints

This directory stores project-local KiCad footprints used by the TapMicro PCB test board.

Rules:

- Prefer KiCad standard footprints when package and land pattern match the selected part.
- Add project-local footprints for BQ25155YFPR, BQ29700DSER, connector variants, or coin-cell holders when the standard footprint is absent or mismatched.
- Name each local footprint with manufacturer package and body size.
- Record each local footprint source in `docs/hardware/tapmicro-parts.md`.
```

- [ ] **Step 5: Add parts document skeleton**

Create `docs/hardware/tapmicro-parts.md` with:

```markdown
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
```

- [ ] **Step 6: Add validation document skeleton**

Create `docs/hardware/tapmicro-validation.md` with:

```markdown
# TapMicro Hardware Validation

## Pre-Power Checks

- [ ] No short between VBUS and GND.
- [ ] No short between BAT_RAW and GND.
- [ ] No short between BAT_PROT and GND.
- [ ] No short between SYS and GND.
- [ ] No short between VDD_3V0 and GND.
- [ ] No short between ESP32_VDD and GND.

## First Power

- [ ] Apply current-limited USB 5 V.
- [ ] Confirm PMIC SYS rail is present.
- [ ] Confirm LDO output is 3.0 V.
- [ ] Confirm ESP32_VDD reaches 3.0 V through I_ESP32 short link.
- [ ] Confirm default charge current does not exceed the selected LIR cell limit.

## USB and Firmware Bring-Up

- [ ] USB-C enumerates ESP32-C3 USB Serial/JTAG in both connector orientations.
- [ ] Firmware downloads over native USB.
- [ ] UART TX/RX test points are electrically reachable.

## Current Measurements

- [ ] Measure I_SYS in deep sleep.
- [ ] Measure I_ESP32 in deep sleep.
- [ ] Measure I_SYS during BLE advertising.
- [ ] Measure I_ESP32 during BLE advertising.
- [ ] Measure VDD_3V0 droop during BLE transmit on LIR2032-class cell.
```

- [ ] **Step 7: Add review document skeleton**

Create `docs/hardware/tapmicro-review.md` with:

```markdown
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
```

- [ ] **Step 8: Run text sanity checks**

Run:

```powershell
rg -n "T[B]D|T[O]DO|FIX[M]E|place[Hh]older|ma[y]be|implement\s+later" docs\hardware circuit_test
rg -n "BQ25155|TPS7A2601|BQ29700|ESP32-C3-MINI-1" docs\hardware\tapmicro-parts.md
git status --short
```

Expected:

- Red-flag scan prints no matches.
- Parts scan prints rows for U1, U2, U3, and U4.
- Git status shows the new library/doc files plus the existing KiCad project files.

- [ ] **Step 9: Commit**

Run:

```powershell
git add circuit_test/sym-lib-table circuit_test/fp-lib-table circuit_test/tapmicro.kicad_sym circuit_test/tapmicro.pretty/README.md docs/hardware/tapmicro-parts.md docs/hardware/tapmicro-validation.md docs/hardware/tapmicro-review.md circuit_test/tapmicro.kicad_pro
git commit -m "chore: add hardware project libraries and docs"
```

Expected: Commit succeeds.

---

### Task 2: Lock Symbols, Footprints, and Net Naming

**Files:**
- Modify: `circuit_test/tapmicro.kicad_sym`
- Modify: `circuit_test/tapmicro.pretty/*.kicad_mod`
- Modify: `docs/hardware/tapmicro-parts.md`
- Modify: `docs/hardware/tapmicro-review.md`

- [ ] **Step 1: Import or create required symbols**

Use KiCad Symbol Editor and vendor EDA models where available. Add project-local symbols for parts absent from KiCad standard libraries:

- `tapmicro:BQ25155YFPR`
- `tapmicro:TPS7A2601DRVR`
- `tapmicro:BQ29700DSER`
- `tapmicro:ESP32-C3-MINI-1`
- Connector and holder symbols only when KiCad standard symbols do not match pin count or pin names.

Verification for each symbol:

- Pin count equals the datasheet package pin count.
- Pin names match datasheet names.
- Power pins use KiCad passive or power input types consistently.
- I2C pins are named `SDA` and `SCL`.
- No hidden power pins are used for PMIC, LDO, protector, or ESP32 module.

- [ ] **Step 2: Import or create required footprints**

Use KiCad Footprint Editor and vendor land patterns. Add project-local footprints for:

- `tapmicro:BQ25155YFPR_20-DSBGA`
- `tapmicro:BQ29700DSER_6-WSON-1.5x1.5mm`
- `tapmicro:TPS7A2601DRVR_6-WSON-2x2mm`
- USB-C connector when the exact selected connector is not covered by a KiCad standard footprint.
- LIR2032 holder when the exact selected holder is not covered by a KiCad standard footprint.

Verification for each footprint:

- Pad count equals the package pad count.
- Pad pitch, body outline, and exposed pad match the selected datasheet land pattern.
- Pin 1 marker is visible on fab and silkscreen.
- Courtyard does not overlap another footprint when placed with 0.25 mm clearance.

- [ ] **Step 3: Add net naming table to review document**

Append this section to `docs/hardware/tapmicro-review.md`:

```markdown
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
```

- [ ] **Step 4: Update parts document with library source**

For every selected part in `docs/hardware/tapmicro-parts.md`, fill the `Footprint` column with either a KiCad standard library footprint name or a `tapmicro:` project footprint name. Add a `Symbol` column with the matching symbol name.

Expected: U1, U2, U3, U4, Q1, J1, J2, BT1, and SW1-SW6 all have symbol and footprint names.

- [ ] **Step 5: Run text sanity checks**

Run:

```powershell
rg -n "tapmicro:BQ25155YFPR|tapmicro:TPS7A2601DRVR|tapmicro:BQ29700DSER" circuit_test docs\hardware
rg -n "VDD_3V0|ESP32_VDD|I_SYS|I_ESP32|PAIR_WAKE" docs\hardware\tapmicro-review.md
git status --short
```

Expected:

- First scan shows symbols or documentation references for PMIC, LDO, and protector.
- Second scan shows required net-name entries.
- Git status shows only Task 2 library and docs edits.

- [ ] **Step 6: Commit**

Run:

```powershell
git add circuit_test/tapmicro.kicad_sym circuit_test/tapmicro.pretty docs/hardware/tapmicro-parts.md docs/hardware/tapmicro-review.md
git commit -m "chore: add hardware symbols footprints and net names"
```

Expected: Commit succeeds.

---

### Task 3: Implement Power, Battery, and Measurement Schematic

**Files:**
- Modify: `circuit_test/tapmicro.kicad_sch`
- Modify: `docs/hardware/tapmicro-parts.md`
- Modify: `docs/hardware/tapmicro-review.md`

- [ ] **Step 1: Add USB-C power input and protection**

In KiCad schematic, add:

- `J1` USB-C receptacle.
- `R_CC1` 5.1 kohm from CC1 to GND.
- `R_CC2` 5.1 kohm from CC2 to GND.
- VBUS ESD / TVS footprint.
- Input capacitor near PMIC input, value from PMIC datasheet.
- Net label `VBUS`.

Expected schematic behavior:

- CC1 and CC2 each terminate to GND.
- VBUS does not connect to ESP32 GPIO.
- VBUS feeds PMIC input only through intended protection/filtering.

- [ ] **Step 2: Add battery connectors and protection**

Add:

- `J2` JST 2-pin LiPo connector with `BAT_RAW` and GND.
- `BT1` LIR2032-compatible holder with `BAT_RAW` and GND.
- `U4` BQ29700DSER battery protector.
- `Q1` dual NMOS protection FET.
- Resistors/capacitors from BQ29700 datasheet application circuit.
- Test points `TP_BAT_RAW`, `TP_BAT_PROT`, and `TP_GND_BAT`.

Expected schematic behavior:

- JST and coin holder positives join at `BAT_RAW`.
- `BAT_RAW` passes through the protection circuit to `BAT_PROT`.
- `BAT_PROT` feeds PMIC BAT.
- Board silkscreen review document states one battery source is installed or connected at a time.

- [ ] **Step 3: Add PMIC and charger configuration**

Add `U2` BQ25155YFPR-class PMIC with:

- IN/VIN connected to `VBUS`.
- BAT connected to `BAT_PROT`.
- SYS or PMID system output connected to `SYS`.
- I2C pins connected to `I2C_SDA` and `I2C_SCL`.
- INT/IRQ connected to a spare ESP32 GPIO or named test point.
- PG/STAT/CE pins connected according to selected datasheet default-safe application circuit.
- Charge-current/default configuration components that set startup current at or below 20 mA.
- Thermistor/TS configuration following selected cell policy. For the test board, use a fixed-safe TS network only when the PMIC datasheet permits charging without a physical thermistor; otherwise route TS to a thermistor footprint at the battery area.

Expected schematic behavior:

- PMIC default does not require ESP32 firmware to limit initial charge current.
- PMIC status is available over I2C.
- PMIC low-power mode pin or command path is documented in `docs/hardware/tapmicro-parts.md`.

- [ ] **Step 4: Add I_SYS current link and 3.0 V LDO**

Add:

- `JP_I_SYS` or `R_I_SYS` series link between `SYS` and `LDO_IN`.
- `U3` TPS7A2601DRVR adjustable LDO.
- Feedback divider setting nominal 3.0 V output.
- LDO input/output capacitors from datasheet.
- Optional bulk capacitors on `VDD_3V0`, including 22 uF and 47 uF footprints.
- Test points `TP_SYS`, `TP_LDO_IN`, `TP_VDD_3V0`.

Expected schematic behavior:

- Removing `JP_I_SYS` or `R_I_SYS` opens the downstream system load for current measurement.
- LDO output net is `VDD_3V0`.
- Feedback divider values are recorded in `docs/hardware/tapmicro-parts.md` with calculated output voltage and divider current.

- [ ] **Step 5: Add I_ESP32 current link**

Add:

- `JP_I_ESP32` or `R_I_ESP32` series link between `VDD_3V0` and `ESP32_VDD`.
- Test points `TP_ESP32_VDD` and nearby GND.

Expected schematic behavior:

- Removing the I_ESP32 link isolates only the ESP32 module rail.
- PMIC, LDO feedback, LEDs, and pull-ups remain outside ESP32-only current measurement.

- [ ] **Step 6: Update hardware review checklist**

Append power-specific checks to `docs/hardware/tapmicro-review.md`:

```markdown
## Power Schematic Checks

- [ ] CC1 and CC2 each have 5.1 kohm Rd to GND.
- [ ] VBUS does not feed an ESP32 GPIO.
- [ ] BAT_RAW passes through BQ29700-class protection before PMIC BAT.
- [ ] PMIC default charge current is at or below the selected LIR cell limit.
- [ ] I_SYS opens the load between PMIC SYS and LDO input.
- [ ] I_ESP32 opens the load between VDD_3V0 and ESP32_VDD.
- [ ] VDD_3V0 is nominal 3.0 V.
- [ ] No ESP32 ADC battery divider is present.
```

- [ ] **Step 7: Run ERC and text checks**

In KiCad GUI:

1. Open `circuit_test/tapmicro.kicad_pro`.
2. Open Schematic Editor.
3. Run Inspect > Electrical Rules Checker.
4. Save the ERC report to `circuit_test/tapmicro-erc.rpt`.

Expected: 0 ERC errors. Warnings are allowed only when documented in `docs/hardware/tapmicro-review.md` with the exact reference designator and reason.

Then run:

```powershell
rg -n "BAT_RAW|BAT_PROT|SYS|LDO_IN|VDD_3V0|ESP32_VDD|I_SYS|I_ESP32" circuit_test\tapmicro.kicad_sch docs\hardware
rg -n "VBUS.*GPIO|ADC.*BAT|BAT.*ADC" circuit_test\tapmicro.kicad_sch docs\hardware
```

Expected:

- First scan shows all required power nets.
- Second scan prints no matches showing a VBUS GPIO detect or ESP32 ADC battery divider.

- [ ] **Step 8: Commit**

Run:

```powershell
git add circuit_test/tapmicro.kicad_sch circuit_test/tapmicro-erc.rpt docs/hardware/tapmicro-parts.md docs/hardware/tapmicro-review.md
git commit -m "feat: add power and battery schematic"
```

Expected: Commit succeeds.

---

### Task 4: Implement ESP32-C3, USB Data, and Debug Schematic

**Files:**
- Modify: `circuit_test/tapmicro.kicad_sch`
- Modify: `docs/hardware/tapmicro-review.md`

- [ ] **Step 1: Add ESP32-C3-MINI-1 module**

Add `U1` ESP32-C3-MINI-1 module.

Connect:

- All module power pins to `ESP32_VDD`.
- All module ground pins to GND.
- Local 10 uF and 0.1 uF decoupling close to module power pins.
- EN reset circuit according to Espressif reference design.
- `GPIO9` to BOOT / download-mode test point and pull condition required by Espressif reference design.

Expected schematic behavior:

- ESP32 module power is downstream of I_ESP32.
- EN and BOOT are accessible from test points.
- GPIO9 is not used as a media key.

- [ ] **Step 2: Add native USB data path**

Connect:

- `GPIO18` to net `USB_D-`.
- `GPIO19` to net `USB_D+`.
- 22 ohm series resistor in each data line.
- Low-capacitance USB ESD close to USB-C connector side.

Expected schematic behavior:

- USB_D- and USB_D+ are not swapped.
- No USB-UART IC exists in the schematic.
- USB data path has no VBUS detect divider.

- [ ] **Step 3: Add I2C pull-ups and PMIC control pins**

Add:

- `I2C_SDA` pull-up to `VDD_3V0`, value between 10 kohm and 47 kohm.
- `I2C_SCL` pull-up to `VDD_3V0`, value between 10 kohm and 47 kohm.
- PMIC INT/IRQ to ESP32 spare GPIO or test point.
- PMIC CE/STAT/PG to ESP32 spare GPIO or test points according to selected PMIC pin availability.

Expected schematic behavior:

- I2C pull-ups are not tied to VBUS or BAT_RAW.
- PMIC status/control has a clear route for firmware or measurement.

- [ ] **Step 4: Add UART and debug test points**

Add test points:

- `TP_UART_TX` on GPIO21.
- `TP_UART_RX` on GPIO20.
- `TP_EN`.
- `TP_BOOT`.
- `TP_GND_DBG`.
- `TP_VDD_3V0_DBG`.
- `TP_I2C_SDA`.
- `TP_I2C_SCL`.

Expected schematic behavior:

- UART test points do not add a USB-UART chip or pull permanent current.
- EN and BOOT can be probed or manually driven.

- [ ] **Step 5: Add MCU debug LED**

Add:

- One LED controlled by GPIO2 through a series resistor.
- 0R resistor or solder bridge that can disconnect the LED from `VDD_3V0` or GPIO.

Expected schematic behavior:

- Removing the LED link fully removes LED current from low-power measurements.
- GPIO2 usage is recorded in the review document as subject to ESP32-C3 strap/default-state review.

- [ ] **Step 6: Update schematic review checklist**

Append:

```markdown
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
```

- [ ] **Step 7: Run ERC and text checks**

In KiCad GUI, run ERC and save `circuit_test/tapmicro-erc.rpt`.

Then run:

```powershell
rg -n "GPIO18|GPIO19|USB_D-|USB_D\\+|GPIO20|GPIO21|GPIO9|GPIO2|I2C_SDA|I2C_SCL" circuit_test\tapmicro.kicad_sch docs\hardware
rg -n "USB-UART|CP210|CH340|FT232|VBUS_DET|VBUS_SENSE" circuit_test docs
```

Expected:

- First scan shows expected ESP32, USB, debug, and I2C references.
- Second scan prints no USB-UART or VBUS-detect implementation matches.
- ERC has 0 errors.

- [ ] **Step 8: Commit**

Run:

```powershell
git add circuit_test/tapmicro.kicad_sch circuit_test/tapmicro-erc.rpt docs/hardware/tapmicro-review.md
git commit -m "feat: add esp32 usb and debug schematic"
```

Expected: Commit succeeds.

---

### Task 5: Implement Button, ESD, and LED Schematic

**Files:**
- Modify: `circuit_test/tapmicro.kicad_sch`
- Modify: `docs/hardware/tapmicro-review.md`

- [ ] **Step 1: Add six active-low buttons**

Add:

- `SW1` PLAY_PAUSE to GPIO0.
- `SW2` PREV to GPIO1.
- `SW3` NEXT to GPIO3.
- `SW4` VOL_UP to GPIO4.
- `SW5` VOL_DOWN to GPIO5.
- `SW6` PAIR_WAKE to GPIO6.

Each switch connects its GPIO net to GND when pressed. Do not add external pull-up resistors unless a datasheet constraint forces one.

Expected schematic behavior:

- Six independent button nets exist.
- No button matrix exists.
- No ADC key ladder exists.

- [ ] **Step 2: Add button protection**

For each button net, add:

- Series resistor from GPIO to switch/protection path, value between 100 ohm and 1 kohm.
- Low-leakage ESD footprint to GND near the button/external touch side.

Expected schematic behavior:

- ESD parts are marked with a clear populate policy in `docs/hardware/tapmicro-parts.md`.
- Button series resistors are placed in schematic between ESP32 GPIO and external touch path.

- [ ] **Step 3: Add PMIC charge-status LED**

Add charge-status LED only according to the selected PMIC status output circuit.

Expected schematic behavior:

- Charge LED current path is tied to USB/PMIC status behavior, not permanently to battery-only sleep current unless the PMIC datasheet requires it.
- LED current-limiting resistor value is recorded in the parts document.

- [ ] **Step 4: Update button review checklist**

Append:

```markdown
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
```

- [ ] **Step 5: Run ERC and text checks**

In KiCad GUI, run ERC and save `circuit_test/tapmicro-erc.rpt`.

Then run:

```powershell
rg -n "PLAY_PAUSE|PREV|NEXT|VOL_UP|VOL_DOWN|PAIR_WAKE" circuit_test\tapmicro.kicad_sch docs\hardware
rg -n "ADC|KEY_LADDER|MATRIX|ROW|COL" circuit_test\tapmicro.kicad_sch docs\hardware
```

Expected:

- First scan shows all six button nets.
- Second scan prints no implementation of an ADC ladder or key matrix. A review checklist line mentioning "No ADC key ladder" is acceptable.
- ERC has 0 errors.

- [ ] **Step 6: Commit**

Run:

```powershell
git add circuit_test/tapmicro.kicad_sch circuit_test/tapmicro-erc.rpt docs/hardware/tapmicro-parts.md docs/hardware/tapmicro-review.md
git commit -m "feat: add media buttons and protection schematic"
```

Expected: Commit succeeds.

---

### Task 6: Schematic Annotation, ERC Cleanup, and BOM Export

**Files:**
- Modify: `circuit_test/tapmicro.kicad_sch`
- Modify: `docs/hardware/tapmicro-parts.md`
- Modify: `docs/hardware/tapmicro-review.md`
- Create: `circuit_test/tapmicro-erc.rpt`
- Create: `circuit_test/tapmicro-bom.csv`

- [ ] **Step 1: Annotate schematic**

In KiCad Schematic Editor:

1. Tools > Annotate Schematic.
2. Use reset existing annotation only when all references are still generic.
3. Save the schematic.

Expected: Every real component has a stable reference designator. Test points and jumpers are also annotated.

- [ ] **Step 2: Assign footprints**

In KiCad Schematic Editor:

1. Tools > Assign Footprints.
2. Assign footprints for every symbol.
3. Use project-local footprints where the parts document says `tapmicro:`.
4. Save.

Expected: No symbol lacks a footprint unless it is a pure net label, graphical symbol, or intentionally non-physical power symbol.

- [ ] **Step 3: Run ERC and resolve errors**

Run ERC in KiCad GUI and save `circuit_test/tapmicro-erc.rpt`.

Expected:

- 0 ERC errors.
- Each remaining ERC warning is listed in `docs/hardware/tapmicro-review.md` under:

```markdown
## ERC Warnings Accepted Before Layout

| Ref / net | Warning | Reason accepted |
| --- | --- | --- |
```

Use an empty table body when there are no warnings.

- [ ] **Step 4: Export BOM**

In KiCad Schematic Editor:

1. Tools > Generate Bill of Materials.
2. Export CSV to `circuit_test/tapmicro-bom.csv`.

Expected CSV fields:

- Reference.
- Quantity.
- Value.
- Footprint.
- Manufacturer part number or selected part.
- Datasheet.

- [ ] **Step 5: Cross-check BOM against parts document**

Run:

```powershell
rg -n "BQ25155|TPS7A2601|BQ29700|ESP32-C3-MINI-1|USB-C|LIR2032|JST" circuit_test\tapmicro-bom.csv docs\hardware\tapmicro-parts.md
rg -n "T[B]D|T[O]DO|FIX[M]E|place[Hh]older|ma[y]be|implement\s+later" circuit_test\tapmicro-bom.csv docs\hardware
```

Expected:

- First scan shows all critical parts in both BOM and parts document.
- Red-flag scan prints no matches.

- [ ] **Step 6: Commit**

Run:

```powershell
git add circuit_test/tapmicro.kicad_sch circuit_test/tapmicro-erc.rpt circuit_test/tapmicro-bom.csv docs/hardware/tapmicro-parts.md docs/hardware/tapmicro-review.md
git commit -m "chore: clean schematic erc and export bom"
```

Expected: Commit succeeds.

---

### Task 7: Configure PCB Stackup, Net Classes, and Board Outline

**Files:**
- Modify: `circuit_test/tapmicro.kicad_pcb`
- Modify: `circuit_test/tapmicro.kicad_pro`
- Modify: `docs/hardware/tapmicro-review.md`

- [ ] **Step 1: Update PCB from schematic**

In KiCad PCB Editor:

1. Tools > Update PCB from Schematic.
2. Import all footprints.
3. Save PCB.

Expected: All schematic footprints appear in PCB Editor with ratsnest connections.

- [ ] **Step 2: Configure 4-layer stackup**

In Board Setup:

- Set copper layers to 4.
- Assign layer intent:
  - F.Cu: components and primary signal routing.
  - In1.Cu: continuous GND plane.
  - In2.Cu: power distribution.
  - B.Cu: secondary signals.
- Keep standard soldermask and silkscreen layers.

Expected: PCB file contains 4 copper layers.

- [ ] **Step 3: Add board outline**

Draw an `Edge.Cuts` outline about 50 x 35 mm.

Expected:

- Board outline is a closed shape.
- USB-C connector sits at one short edge.
- ESP32 antenna can face an edge with required keepout.
- Battery connector/holder and six buttons fit without antenna keepout violations.

- [ ] **Step 4: Configure net classes**

In Board Setup > Design Rules > Net Classes, create:

| Net class | Nets | Width | Clearance | Notes |
| --- | --- | --- | --- | --- |
| Default | signals | 0.20 mm | 0.20 mm | Keep project default unless fab requires larger. |
| USB_FS | USB_D-, USB_D+ | 0.20 mm | 0.20 mm | Route as short pair; full-speed USB. |
| Power | VBUS, BAT_RAW, BAT_PROT, SYS, LDO_IN, VDD_3V0, ESP32_VDD | 0.35 mm or wider | 0.20 mm | Widen according to current path and layout space. |
| GND | GND | zone fill | 0.20 mm | L2 continuous plane and stitching vias. |

Expected: Required power and USB nets belong to explicit net classes.

- [ ] **Step 5: Add PCB review checks**

Append:

```markdown
## PCB Setup Checks

- [ ] PCB has 4 copper layers.
- [ ] Board outline is about 50 x 35 mm.
- [ ] USB-C is at a board edge.
- [ ] ESP32 antenna can face a board edge with keepout preserved.
- [ ] USB_D- and USB_D+ are in USB_FS net class.
- [ ] VBUS, BAT_RAW, BAT_PROT, SYS, LDO_IN, VDD_3V0, and ESP32_VDD are in Power net class.
```

- [ ] **Step 6: Run DRC setup check**

In KiCad GUI:

1. Open PCB Editor.
2. Run Inspect > Design Rules Checker.
3. Save report to `circuit_test/tapmicro-drc.rpt`.

Expected: At this stage, unrouted-net warnings are expected. Board setup errors, layer errors, and outline errors must be resolved before commit.

- [ ] **Step 7: Commit**

Run:

```powershell
git add circuit_test/tapmicro.kicad_pcb circuit_test/tapmicro.kicad_pro circuit_test/tapmicro-drc.rpt docs/hardware/tapmicro-review.md
git commit -m "feat: configure pcb stackup outline and net classes"
```

Expected: Commit succeeds.

---

### Task 8: Place Components and Enforce Keepouts

**Files:**
- Modify: `circuit_test/tapmicro.kicad_pcb`
- Modify: `docs/hardware/tapmicro-review.md`

- [ ] **Step 1: Place ESP32 module and antenna keepout**

Place ESP32-C3-MINI-1:

- Antenna at board edge.
- Antenna keepout drawn using keepout area or rule area according to Espressif module guidance.
- No copper zones, traces, vias, components, battery holder metal, or silkscreen clutter in prohibited keepout.

Expected: ESP32 antenna keepout can be visually inspected and is listed in review document.

- [ ] **Step 2: Place USB-C and USB protection**

Place:

- USB-C connector at board edge.
- USB ESD close to connector.
- USB 22 ohm series resistors between connector/ESD and ESP32 USB pins.

Expected: USB_D-/USB_D+ path is short and does not cross the antenna keepout.

- [ ] **Step 3: Place power chain**

Place in a compact power area:

- Battery connectors/holder.
- Battery protection IC and dual FET.
- PMIC.
- I_SYS link.
- LDO.
- I_ESP32 link.
- PMIC and LDO input/output capacitors close to their pins.
- Bulk capacitor footprints close to VDD_3V0 and ESP32_VDD.

Expected: Power flow is physically readable from battery/USB to PMIC to LDO to ESP32.

- [ ] **Step 4: Place buttons and test points**

Place:

- Six buttons in an ergonomic test layout.
- Button labels on silkscreen: PLAY, PREV, NEXT, VOL+, VOL-, PAIR.
- UART, EN, BOOT, I2C, rail, and current-measurement test points.
- I_SYS and I_ESP32 links where meter probes can reach them.

Expected: Button operation and measurement access are not blocked by USB cable, battery holder, or board edge.

- [ ] **Step 5: Add placement review checks**

Append:

```markdown
## Placement Checks

- [ ] ESP32 antenna keepout is drawn and unobstructed.
- [ ] USB ESD is near USB-C connector.
- [ ] PMIC and LDO decoupling capacitors are near their pins.
- [ ] I_SYS and I_ESP32 links are probe-accessible.
- [ ] Six button labels are visible.
- [ ] Coin-cell holder metal does not enter antenna keepout.
```

- [ ] **Step 6: Run DRC placement check**

Run DRC in KiCad GUI and save `circuit_test/tapmicro-drc.rpt`.

Expected: Remaining DRC issues are limited to unrouted nets and documented footprint courtyard issues that will be resolved during routing. No antenna keepout violation is accepted.

- [ ] **Step 7: Commit**

Run:

```powershell
git add circuit_test/tapmicro.kicad_pcb circuit_test/tapmicro-drc.rpt docs/hardware/tapmicro-review.md
git commit -m "feat: place pcb components and keepouts"
```

Expected: Commit succeeds.

---

### Task 9: Route PCB, Fill Planes, and Pass DRC

**Files:**
- Modify: `circuit_test/tapmicro.kicad_pcb`
- Modify: `docs/hardware/tapmicro-review.md`
- Create: `circuit_test/tapmicro-drc.rpt`

- [ ] **Step 1: Route USB signals**

Route:

- USB_D- and USB_D+ as a short pair.
- Avoid stubs.
- Keep return path over continuous ground.
- Do not route through antenna keepout.

Expected: USB path is visibly short and clean for USB 2.0 full-speed.

- [ ] **Step 2: Route power paths**

Route:

- VBUS from USB-C protection to PMIC input.
- BAT_RAW through protector to BAT_PROT.
- BAT_PROT to PMIC BAT.
- SYS through I_SYS to LDO_IN.
- VDD_3V0 through I_ESP32 to ESP32_VDD.

Expected:

- Power traces are wider than default signal traces.
- PMIC/LDO capacitors connect with short paths.
- Current measurement links are truly series elements.

- [ ] **Step 3: Route buttons and debug**

Route:

- Six button GPIO nets.
- I2C_SDA and I2C_SCL.
- UART test point nets.
- EN and BOOT test point nets.
- Debug LED net.

Expected:

- Button traces avoid antenna keepout.
- Debug/test nets do not create long loops through RF area.

- [ ] **Step 4: Add planes and stitching**

Add:

- Continuous GND plane on L2.
- GND zones on F.Cu and B.Cu where helpful.
- Power distribution on In2.Cu for selected power nets.
- Stitching vias around board edge, USB area, PMIC/LDO power area, and ESP32 ground area.

Expected:

- Antenna keepout rules are preserved.
- USB and ESP32 have continuous ground reference outside keepout.

- [ ] **Step 5: Add final silkscreen**

Add clear labels:

- TapMicro.
- USB.
- LiPo polarity.
- LIR2032 polarity.
- PLAY, PREV, NEXT, VOL+, VOL-, PAIR.
- I_SYS.
- I_ESP32.
- VBUS, BAT, SYS, VDD_3V0, ESP32_VDD, GND test points.
- CR2032 warning text: `LIR ONLY`.

Expected: Silkscreen is readable and does not overlap exposed pads.

- [ ] **Step 6: Run final DRC**

Run DRC in KiCad GUI and save `circuit_test/tapmicro-drc.rpt`.

Expected:

- 0 DRC errors.
- 0 unconnected nets.
- Remaining warnings are listed in `docs/hardware/tapmicro-review.md` under:

```markdown
## DRC Warnings Accepted Before Fabrication

| Item | Warning | Reason accepted |
| --- | --- | --- |
```

Use an empty table body when there are no warnings.

- [ ] **Step 7: Run net text checks**

Run:

```powershell
rg -n "I_SYS|I_ESP32|LIR ONLY|USB_D-|USB_D\\+|ESP32_VDD|VDD_3V0" circuit_test\tapmicro.kicad_pcb circuit_test\tapmicro.kicad_sch docs\hardware
rg -n "CR2032" circuit_test\tapmicro.kicad_pcb docs\hardware
```

Expected:

- First scan shows current links, USB nets, and rail labels.
- Second scan shows only warning/context text that prevents non-rechargeable CR2032 charging.

- [ ] **Step 8: Commit**

Run:

```powershell
git add circuit_test/tapmicro.kicad_pcb circuit_test/tapmicro-drc.rpt docs/hardware/tapmicro-review.md
git commit -m "feat: route pcb and pass drc"
```

Expected: Commit succeeds.

---

### Task 10: Generate Fabrication Outputs and Final Hardware Review

**Files:**
- Modify: `docs/hardware/tapmicro-review.md`
- Modify: `docs/hardware/tapmicro-validation.md`
- Create: `circuit_test/fabrication/`
- Create: `circuit_test/fabrication/*`

- [ ] **Step 1: Generate fabrication directory**

Run:

```powershell
New-Item -ItemType Directory -Force -Path circuit_test\fabrication
```

Expected: Directory exists.

- [ ] **Step 2: Generate Gerbers and drill files**

In KiCad PCB Editor:

1. File > Fabrication Outputs > Gerbers.
2. Output to `circuit_test/fabrication/gerbers/`.
3. Include F.Cu, In1.Cu, In2.Cu, B.Cu, soldermask, silkscreen, paste, Edge.Cuts, and fab layers.
4. Generate drill files to `circuit_test/fabrication/drill/`.

Expected:

- Gerber files exist for all copper layers and Edge.Cuts.
- Drill files exist for plated and non-plated holes when both are present.

- [ ] **Step 3: Generate assembly outputs**

In KiCad:

1. Export position file to `circuit_test/fabrication/tapmicro-pos.csv`.
2. Export BOM to `circuit_test/fabrication/tapmicro-bom.csv`.
3. Export PDF schematic to `circuit_test/fabrication/tapmicro-schematic.pdf`.

Expected: BOM, position file, and schematic PDF exist.

- [ ] **Step 4: Review fabrication outputs**

Open Gerbers in KiCad Gerber Viewer or another Gerber viewer.

Check:

- Board outline is closed.
- 4 copper layers are present.
- USB-C pads and PMIC DSBGA pads are present.
- ESP32 antenna keepout has no copper.
- Silkscreen labels are readable.
- No silkscreen crosses pads.

Record result in `docs/hardware/tapmicro-review.md`:

```markdown
## Fabrication Output Review

- [ ] Gerbers opened in viewer.
- [ ] 4 copper layers present.
- [ ] Edge.Cuts outline closed.
- [ ] ESP32 antenna keepout clear.
- [ ] USB-C and PMIC fine-pitch pads present.
- [ ] Silkscreen labels readable.
- [ ] Assembly outputs generated.
```

- [ ] **Step 5: Final validation document update**

Append to `docs/hardware/tapmicro-validation.md`:

```markdown
## Required Lab Equipment

- Current-limited bench supply.
- Digital multimeter.
- Microamp-capable current meter or source-measure unit.
- USB-C cable with data lines.
- LIR2032-class rechargeable lithium-ion coin cell.
- Single-cell LiPo test pack.
- Oscilloscope for VDD_3V0 transient checks.

## Acceptance Targets for First Article

- USB download works in both USB-C orientations.
- VDD_3V0 measures 3.0 V within selected LDO tolerance.
- PMIC default charge current is within selected cell limit.
- I_SYS and I_ESP32 can be opened and measured independently.
- BLE transmit does not pull ESP32_VDD below ESP32-C3-MINI-1 minimum operating voltage.
- Deep-sleep current is measured with debug LED disconnected.
```

- [ ] **Step 6: Run final repository checks**

Run:

```powershell
rg -n "T[B]D|T[O]DO|FIX[M]E|place[Hh]older|ma[y]be|implement\s+later" docs circuit_test
rg -n "I_SYS|I_ESP32|VDD_3V0|ESP32_VDD|LIR ONLY|BQ25155|TPS7A2601|BQ29700" docs circuit_test
git status --short
```

Expected:

- Red-flag scan prints no matches.
- Required-feature scan prints references across schematic, PCB, and docs.
- Git status shows fabrication files and documentation edits intended for this task.

- [ ] **Step 7: Commit**

Run:

```powershell
git add docs/hardware/tapmicro-review.md docs/hardware/tapmicro-validation.md circuit_test/fabrication
git commit -m "chore: add fabrication outputs and validation checklist"
```

Expected: Commit succeeds.

---

## Completion Criteria

Implementation is complete when:

- Schematic ERC has 0 errors.
- PCB DRC has 0 errors and 0 unconnected nets.
- BOM includes ESP32-C3-MINI-1, BQ25155-class PMIC, TPS7A2601-class 3.0 V LDO, BQ29700-class battery protector, dual protection FET, USB-C, JST LiPo connector, LIR2032 holder, six buttons, current links, ESD parts, and test points.
- PCB is 4 layers with a continuous L2 GND plane.
- ESP32 antenna keepout is preserved.
- USB-C routes to ESP32 GPIO18/19 through 22 ohm series resistors and ESD.
- I_SYS and I_ESP32 measurement links are accessible.
- Hardware validation document covers pre-power, USB, BLE bring-up support, current measurement, charging, and LIR/LiPo testing.

## Self-Review Result

Spec coverage:

- Engineering test board size, 4-layer stackup, and antenna keepout are covered by Tasks 7-9.
- Low-power PMIC, 3.0 V LDO, battery protection, low-current charging, and PMIC-only battery status are covered by Tasks 2-3.
- USB-C native USB, no USB-UART, UART test points, EN/BOOT, and no VBUS detect GPIO are covered by Task 4.
- Six active-low independent buttons and button ESD are covered by Task 5.
- Whole-board and ESP32-only current measurements are covered by Tasks 3, 8, 9, and 10.
- ERC, DRC, BOM, fabrication, and validation outputs are covered by Tasks 6, 9, and 10.

Known split:

- BLE HID firmware is intentionally outside this hardware plan. A firmware plan should start after the schematic locks GPIO assignments.
