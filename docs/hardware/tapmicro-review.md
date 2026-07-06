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
