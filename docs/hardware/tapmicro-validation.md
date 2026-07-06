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
