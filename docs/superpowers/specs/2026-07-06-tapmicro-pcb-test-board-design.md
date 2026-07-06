# TapMicro ESP32-C3 BLE HID PCB Test Board Design

Date: 2026-07-06

## Purpose

TapMicro is an ESP32-C3-MINI-1 based BLE HID media-key test board. The board is an engineering validation platform, not the final miniaturized product. It prioritizes low-power validation, BLE HID behavior, battery/USB power testing, and convenient measurement access.

The board controls phone media functions over BLE HID:

- Play / pause
- Previous track
- Next track
- Volume up
- Volume down
- Pair / wake / function

## Approved Direction

Use a 4-layer engineering test board around 50 x 35 mm. Keep USB-C download/debug, USB-C charging, low-power power-path management, board-level battery protection, current measurement jumpers, and a small number of debug points.

Use this system architecture:

```text
USB-C VBUS
  -> input protection / ESD
  -> low-power I2C power-path charger / PMIC
  -> SYS rail
  -> I_SYS current test point
  -> 3.0 V low-Iq LDO
  -> I_ESP32 current test point
  -> ESP32-C3-MINI-1

JST LiPo or LIR coin-cell holder
  -> single-cell lithium protection IC + dual MOSFET
  -> PMIC BAT
```

## Goals

- Verify ESP32-C3-MINI-1 BLE HID media-key behavior with phones.
- Verify deep-sleep current in battery-powered mode.
- Compare whole-board current and ESP32-only current.
- Support USB-C native USB Serial/JTAG flashing and debugging.
- Support USB-C low-current battery charging and power-path operation.
- Support both JST single-cell LiPo and LIR-series rechargeable lithium-ion coin cells, with one battery type installed at a time.
- Keep default hardware safe for LIR2032-class cells without relying on firmware.

## Non-Goals

- Final product miniaturization.
- USB-UART bridge support.
- ADC resistor-divider battery measurement from ESP32.
- 32.768 kHz external crystal.
- Support for non-rechargeable CR-series coin cells.
- Support for ML/VL rechargeable coin cells with different charging requirements.

## Key References

- Espressif ESP32-C3-MINI-1 datasheet: https://www.espressif.com/sites/default/files/documentation/esp32-c3-mini-1_datasheet_en.pdf
- TI BQ25155 datasheet: https://www.ti.com/lit/ds/symlink/bq25155.pdf
- TI BQ25180 datasheet: https://www.ti.com/lit/gpn/BQ25180
- TI BQ25120A datasheet: https://www.ti.com/lit/ds/symlink/bq25120a.pdf

## Power Design

The board shall use a low-standby-current power-path charger / PMIC followed by a separate low-Iq 3.0 V LDO for ESP32 power. This keeps charger state management and ESP32 supply measurement separate and easy to validate.

PMIC requirements:

- Single-cell lithium battery charging.
- Power-path operation for USB-powered use while charging.
- I2C control/status interface.
- Hardware default charge current in the 10-20 mA range, with 20 mA as the maximum design target before final cell verification.
- Safe default configuration before ESP32 firmware starts.
- Battery/charger/fault status readable over I2C.
- Battery voltage or battery state reporting through the PMIC, preferably via integrated ADC.
- Low-power mode such as ship mode or shutdown.
- Optional INT/STAT/PG/CE pins exposed to ESP32 or test points where available.

Preferred PMIC evaluation direction:

- BQ25155-class PMIC first, because it combines power-path charging, I2C, ADC/status functions, and ship-mode behavior.
- BQ25180-class charger as a lighter backup if exact battery-voltage telemetry is not required.
- BQ25120A-class wearable PMIC only if its integrated regulator/power architecture is clearly useful enough to justify the extra complexity.

LDO requirements:

- Fixed 3.0 V output by default.
- Low quiescent current, preferably nA to low-uA class.
- Able to support ESP32-C3 BLE transmit current transients. Use a part with sufficient peak capability and validate with output capacitance.
- Leave footprint/configuration flexibility to evaluate a 3.3 V variant if needed.
- Place local decoupling at the ESP32 module and extra bulk capacitance near the LDO output.

3.0 V is acceptable because ESP32-C3-MINI-1 supports a 3.0 V to 3.6 V supply range. The design must still account for LDO dropout, RF current spikes, cell internal resistance, and brownout margin.

## Battery and Protection

Battery inputs:

- JST 2-pin connector for a single-cell LiPo.
- LIR2032/LIR-series rechargeable lithium-ion coin-cell holder.
- Only one battery source is installed or connected at a time.

Battery protection:

- Add board-level single-cell lithium protection using a low-Iq protection IC and dual MOSFET.
- Protection shall include over-charge, over-discharge, over-current, and short-circuit protection.
- Protection circuit sits between the physical battery connector/holder and PMIC BAT.
- Provide battery-side and protected-battery-side test points.
- The board is designed for rechargeable lithium cells only. Non-rechargeable CR2032 cells must not be charged on this board.

Charging:

- Default charge current is fixed low, targeting up to 20 mA.
- The exact default value must be checked against the selected LIR cell datasheet before PCB release.
- LiPo charging is allowed but intentionally slow.
- Firmware may adjust PMIC settings after boot, but safety does not depend on firmware configuration.

## Measurement and Low-Power Isolation

Current measurement:

- I_SYS: series jumper / 0R / sampling-resistor footprint between PMIC SYS and the 3.0 V LDO input.
- I_ESP32: series jumper / 0R / sampling-resistor footprint between LDO output and ESP32 module supply.
- Provide test points for USB VBUS, protected BAT, SYS, LDO IN, VDD_3V0, ESP32_VDD, and GND.

Low-power isolation:

- No ESP32 ADC battery divider is used.
- PMIC status is read over I2C.
- I2C pull-ups shall connect to VDD_3V0 and use conservative values such as 10 kohm to 47 kohm.
- MCU debug LED must be disconnectable with 0R or solder bridge.
- Charge-status LED must not consume current in battery-only deep sleep unless explicitly intended by the PMIC design.
- ESD devices and protection ICs must be selected for low leakage.

## ESP32-C3 and GPIO

Module:

- ESP32-C3-MINI-1.
- Native USB Serial/JTAG is used for download and debug.
- No USB-UART bridge.
- No external 32.768 kHz crystal.

Initial GPIO allocation:

| Function | GPIO |
| --- | --- |
| USB_D- | GPIO18 |
| USB_D+ | GPIO19 |
| I2C_SDA | GPIO8 |
| I2C_SCL | GPIO10 |
| BOOT / download-mode test point | GPIO9 |
| Debug LED | GPIO2 |
| UART_RX test point | GPIO20 |
| UART_TX test point | GPIO21 |
| PLAY_PAUSE | GPIO0 |
| PREV | GPIO1 |
| NEXT | GPIO3 |
| VOL_UP | GPIO4 |
| VOL_DOWN | GPIO5 |
| PAIR_WAKE | GPIO6 |

Before schematic release, verify all strapping pins, default boot states, USB requirements, and deep-sleep wake capabilities against the ESP32-C3-MINI-1 datasheet and ESP-IDF constraints. If a conflict exists, preserve USB, BOOT, I2C, and wake reliability first, then reassign media-key GPIOs.

## Buttons

- Use 6 independent physical buttons.
- Each button uses one GPIO.
- Button connects GPIO to GND when pressed.
- Use ESP32 internal pull-ups.
- Each button line gets a series resistor, typically 100 ohm to 1 kohm.
- Each externally touched button line should have a low-leakage ESD footprint.
- No ADC key ladder.
- No key matrix.

Firmware behavior expected from hardware:

- Wake from deep sleep on button press.
- Send BLE HID media command after wake.
- Support short press, long press, and future combination-key behavior in firmware.

## USB-C and Debug

USB-C:

- USB-C device/UFP port.
- CC1 and CC2 each use 5.1 kohm Rd to GND.
- VBUS feeds the PMIC input through protection and required input capacitance.
- D+ and D- connect to ESP32-C3 native USB pins.
- D+ and D- each include 22 ohm series resistance.
- Add low-capacitance USB data ESD close to the connector.
- Add VBUS protection appropriate for USB-C input.
- Do not connect USB VBUS detection to an ESP32 GPIO.

Debug:

- Primary flashing/debugging via USB Serial/JTAG.
- Add UART test points: TX, RX, GND, VDD_3V0.
- Add EN, BOOT/GPIO9, GND, and VDD_3V0 test points.
- Add I2C_SCL, I2C_SDA, and PMIC INT/STAT/PG/CE test points when the final PMIC pinout allows.

## LEDs

- Add PMIC/charger status LED as supported by the PMIC.
- Add one ESP32-controlled debug LED.
- Debug LED must be removable from the current path with 0R or solder bridge.
- Firmware must keep the debug LED off during low-power validation unless explicitly testing LED current.

## PCB Stackup and Layout

Use 4 layers:

- L1: components and primary signal routing.
- L2: continuous GND reference plane.
- L3: power distribution for VBUS, protected BAT, SYS, VDD_3V0, and ESP32_VDD.
- L4: secondary signals and local power routing.

ESP32-C3-MINI-1 layout:

- Place module antenna at the board edge.
- Follow Espressif antenna keepout requirements.
- No copper, traces, components, or battery metal under/near the antenna keepout as prohibited by the module guide.
- Keep button and PMIC switching/noisy routes away from the antenna area.
- Place 10 uF + 0.1 uF decoupling close to module supply pins.
- Add 22 uF or 47 uF optional bulk capacitance on VDD_3V0 for LIR coin-cell transient testing.

USB layout:

- Keep D+/D- short and routed as a pair.
- USB 2.0 full-speed routing is sufficient.
- Put ESD close to the connector.
- Place 22 ohm series resistors according to final routing, typically near the ESP32 side.

Power layout:

- Keep PMIC, protection IC, LDO, and measurement jumpers grouped.
- Use short, wide routes for battery, SYS, and charging current paths.
- Make I_SYS and I_ESP32 physically easy to access.
- Clearly label battery polarity and current measurement points in silkscreen.

Button layout:

- Arrange six keys for easy manual testing.
- Use clear silkscreen labels for media functions.
- Keep button traces away from the antenna keepout.
- Place ESD/series protection where it best protects the external touch path without hurting layout clarity.

## Validation Plan

Bring-up checks:

- Verify no shorts on VBUS, BAT, SYS, VDD_3V0, and ESP32_VDD.
- Verify PMIC default charge current with a current-limited bench supply and a safe test load/cell.
- Verify LDO output is 3.0 V.
- Verify ESP32 USB Serial/JTAG enumeration and firmware download.

Functional checks:

- Pair with a phone as BLE HID media controller.
- Verify all six buttons map to the intended media/function behavior.
- Verify deep-sleep wake from each button.
- Verify pairing/function key long-press behavior in firmware.

Power checks:

- Measure I_SYS in deep sleep, active BLE advertising, BLE connection, and button wake/send/sleep cycle.
- Measure I_ESP32 in the same states.
- Compare battery-only, USB-powered, and charging states.
- Verify PMIC low-power / ship-mode behavior if supported.
- Verify debug LED disconnected and charge LED behavior during battery-only sleep.

Battery checks:

- Validate with JST LiPo.
- Validate with LIR2032/LIR-series rechargeable coin cell.
- Measure VDD_3V0 droop during BLE transmit on LIR cell.
- Adjust BLE transmit power, connection interval, capacitance, or LDO choice if brownout or reset occurs.

USB and ESD checks:

- Verify USB download stability with normal cables.
- Verify USB-C orientation independence.
- Verify button operation remains reliable after ESD part placement and series resistance.

## Risks and Mitigations

| Risk | Mitigation |
| --- | --- |
| LIR2032 internal resistance causes VDD droop during BLE TX | Use 3.0 V rail, low-dropout LDO, local bulk capacitance, and firmware TX power tuning. |
| PMIC consumes too much sleep current | Select uA/nA-class PMIC modes and measure I_SYS separately from I_ESP32. |
| Charger default current is unsafe for selected LIR cell | Hardware default current must be checked against the exact cell datasheet before PCB release. |
| ESP32 strapping pin conflict | Recheck GPIO allocation before schematic release and reassign media keys if needed. |
| LED or I2C pull-ups pollute sleep-current measurement | Make debug LED disconnectable and use conservative pull-up values tied to VDD_3V0. |
| ESD leakage masks true deep-sleep current | Use low-leakage protection devices and compare I_SYS/I_ESP32 measurements. |
| USB-C VBUS powers unintended paths in battery mode | Avoid MCU VBUS detect divider and verify PMIC reverse leakage behavior. |

## Acceptance Criteria

The design is ready for schematic implementation when:

- The PMIC candidate satisfies low-current charging, power-path, I2C status/control, and low-power-mode requirements.
- The selected LDO supports 3.0 V operation and ESP32 BLE transients.
- GPIO allocation is checked against ESP32-C3 boot and wake constraints.
- Battery protection IC leakage and trip thresholds are compatible with LIR and LiPo tests.
- KiCad schematic includes separate I_SYS and I_ESP32 measurement points.
- PCB layout preserves ESP32-C3-MINI-1 antenna keepout and 4-layer ground reference.
