# OpenESL-5601B — Development Preview

[简体中文](README_CN.md) · [Hardware](hardware/README.md) · [Support development](DONATE.md)

**V09-dev | Host-tested source only | NOT FLASHABLE**

Independent firmware development for repurposing the Hanshow 5601-B electronic shelf label as a reusable tri-color e-paper display. This community project is not affiliated with the original manufacturer.

<img src="docs/images/5601b-preview-en.webp" alt="Illustrative examples of clock, parking notice, custom label, image and Bluetooth sync" width="640">

*Illustrative use cases, not photographs of working V09-dev firmware.*

## Hardware

- TI CC2640R2F wireless MCU; PCB marking HS_EL5102_1M_56_01.
- 212 × 104, black/white/red e-paper display; exact controller pending identification.
- MUSE LAB XDS110 V1.0 debugger; five-wire method including reset confirmed by project owner. See [hardware photos and wiring notes](hardware/programmer.md) before connecting.

## What works in host tests

- Two-plane image buffer, transfer validation, display callback, CRC checks and transport state handling.
- Preliminary clock with daytime/nighttime scheduling, numeric renderer and measured telemetry interface.
- Panel byte orientation and polarity mapping; target-specific integration remains pending.

## Build and test on a computer

```sh
cd firmware-next
make clean test
ASAN_OPTIONS=detect_leaks=0 make sanitize
make clean
```

A C99 compiler and GNU Make are required. Eight host test groups pass; this does **not** prove device compatibility. No CC2640R2F target build, physical display test, or working radio has been completed for this preview. **Do not flash the host executable.**

See [source overview](firmware-next/README.md), [test record](firmware-next/docs/verification.md), [target integration plan](firmware-next/platform/cc2640r2/README.md), and [hardware acceptance gates](docs/hardware-test.md).

## Roadmap

1. Verify display part number and controller, board pin mapping and power.
2. Build and link the target adaptation against the TI software development kit.
3. Validate actual Bluetooth communication, three-color refresh, clock and power.
4. Publish one verified firmware and instructions for changing the device number and building from source.

## License and scope

Original preview source and associated original text documentation: [MIT License](LICENSE). Hardware photos and illustrative posters are supplied or approved by the project owner for documentation; third-party names and marks identify the hardware and are not licensed by this project. No legacy firmware binaries, patches, legacy client source, vendor SDK or vendor libraries are included. See [release scope](docs/provenance.md).

[Voluntary donations](DONATE.md) are welcome and never required.
