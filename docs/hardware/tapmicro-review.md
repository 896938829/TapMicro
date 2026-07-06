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
