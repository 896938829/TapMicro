# TapMicro Project Footprints

This directory stores project-local KiCad footprints used by the TapMicro PCB test board.

Rules:

- Prefer KiCad standard footprints when package and land pattern match the selected part.
- Add project-local footprints for BQ25155YFPR, BQ29700DSER, connector variants, or coin-cell holders when the standard footprint is absent or mismatched.
- Verified or datasheet-derived project footprints may use exact part/package names.
- Unverified mechanical/test placeholders must include `_Test` in the footprint name.
- Before fabrication, every `_Test` footprint must either be replaced with an exact selected-part footprint or explicitly verified and renamed/documented.
- Record each local footprint source in `docs/hardware/tapmicro-parts.md`.
