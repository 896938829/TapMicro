# TapMicro Project Footprints

This directory stores project-local KiCad footprints used by the TapMicro PCB test board.

Rules:

- Prefer KiCad standard footprints when package and land pattern match the selected part.
- Add project-local footprints for BQ25155YFPR, BQ29700DSER, connector variants, or coin-cell holders when the standard footprint is absent or mismatched.
- Name each local footprint with manufacturer package and body size.
- Record each local footprint source in `docs/hardware/tapmicro-parts.md`.
