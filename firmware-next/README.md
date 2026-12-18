# OpenESL-5601B — independent firmware reconstruction (V09-dev)

This is the first *source* milestone, not a flashable image and not a completed V09 release. No original binary or source from the unlicensed historical projects is included in this directory. It implements the application's externally observed interoperability contract in portable C99, using original code rather than copying application implementations. The original source in this preview is provided under the [MIT License](../LICENSE).

## Build and verify / 编译与验证

```sh
cd firmware-next
make test
make sanitize
```

Requires a C99 compiler and GNU Make. Native host tests use a simulated display/transport and do not call hardware. In a debugger/sandbox that cannot run LeakSanitizer, use `ASAN_OPTIONS=detect_leaks=0 make sanitize`; this firmware core does not use dynamic allocation.

### Implemented

- 5601-B profile and V08-compatible request framing, version 9 development identifier, dynamic capability flags.
- 212 × 104 column-packed framebuffer, black and red planes, 2756 bytes per plane, 5512 bytes total.
- Strict chunk ordering/length checks, CRC-32, incomplete-transfer refusal, abort, inactivity/disconnect handling; defer success reply until the display backend reports completion.
- Single-client transport bridge, subscription checks, notification backpressure retry, no stale display acknowledgement to another connection.
- UTC+8 date/time, preliminary original numeric bitmap rendering and chip temperature input; 2-minute daytime/5-minute overnight refresh scheduling (08:00–22:00). Only refresh in clock mode.
- Panel memory mapping utility with selectable orientation and bit polarity; no guessed controller initialization or pin numbers.
- Battery telemetry interface reports measured samples only; no invented voltage or claimed physical measurements.

### Pending

- Actual CC2640R2F BLE characteristic and advertisement integration in the vendor SDK; target link/map, stack/RAM budget, and RF operation.
- Exact PCB GPIO mapping, display flex/controller identification, physical SPI/power/refresh sequence, low-power sleep, actual timer/temperature/voltage sampling, battery calibration and flash protection.
- Full display parity: Chinese weekday and lunar calendar, battery icon, boot QR, original layout, refresh waveform and current consumption.
- Hardware unit tests, and testing the existing browser with an actual device. Version 9 here denotes an experimental protocol-compatible core, not a certified device.
- Third-party SDK components must remain subject to their own terms. No legacy firmware is required to run these tests.

See [CC2640R2F integration](platform/cc2640r2/README.md) and [test record](docs/verification.md). Do not flash a host test executable.
