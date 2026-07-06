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

- The Task 3 schematic intentionally omits ESP32, native USB data, buttons, and debug LED circuitry for later tasks.
- `J1` D+/D-/SBU pins are marked no-connect in this task until native USB data is implemented.
- `U4` and `Q1` are drawn as a low-side lithium protector. `GND_BAT` is raw cell negative; board `GND` is the protected return.
- Q1 uses the local generic common-drain dual-NMOS mapping `S1 = GND_BAT`, `G1 = BQ_DOUT`, `S2 = GND`, `G2 = BQ_COUT`, and `D1/D2 = BAT_FET_DRAIN`.
- `R_BAT_PROT` is a 0R/net-tie positive rail link between `BAT_RAW` and `BAT_PROT` so PMIC BAT uses the protected-side net name while the protector opens the return path.
- `TP_VBUS` provides USB input rail test access.
- Final PCB silkscreen should state one battery source is installed or connected at a time.
- BQ25155 startup charge current must be validated against the exact BQ25155 default/NVM settings and the selected LIR cell data before PCB release.
- KiCad-native ERC was not run in this environment; see `circuit_test/tapmicro-erc.rpt` for fallback text checks.
