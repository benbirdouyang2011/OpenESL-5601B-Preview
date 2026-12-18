# CC2640R2F target integration / CC2640R2F 实机移植

## Toolchain selected

Use TI SimpleLink CC2640R2 SDK 5.30.01.11 as the candidate vendor baseline for a new build (not a claim that V08 was built with this version). TI documents CCS 9.0.0.00013/TI ARM compiler 18.12.2.LTS/XDCTools 3.51.03.28 and IAR EWARM 8.32.2. Download SDK and review licenses yourself; do not copy vendor binary libraries into this repo. Official release notes: https://software-dl.ti.com/simplelink/esd/simplelink_cc2640r2_sdk/5.30.01.11/exports/release_notes_simplelink_cc2640r2_sdk_5_30_01_11.html

On Windows use CCS to import the SDK's CC2640R2 LaunchPad BLE-Stack (not BLE5-Stack unless chosen and revalidated) simple_peripheral example under examples/rtos/CC2640R2_LAUNCHXL/blestack/simple_peripheral. Build the pristine official example first; consult SDK project-specific stack/app build steps. Do not flash unmodified LaunchPad configuration onto the label. Add include/ to application includes and src/*.c to the application project. No vendor code is provided here, and no CCS target compilation has been performed here.

## Application glue (integration contract, actual vendor adapter still pending)

- Allocate one static esl_link object; call esl_link_init with display, temperature, and notify callbacks and *only verified capabilities*. Use static storage for the framebuffer, not task stack.
- Register service UUID f000fff0-0451-4000-b000-000000000000 and characteristic f000fff1-0451-4000-b000-000000000000 with Write Without Response + Notify and a client characteristic configuration descriptor. UUID byte order must follow TI SDK representation. GATT layer should enforce a single authorized connection and appropriate consent/security; legacy browser compatibility is not a claim of authentication. Advertise a unique 5601-B number; do not clone a factory MAC address.
- Route connect/disconnect/notification subscription changes to esl_link_connect, esl_link_disconnect, esl_link_subscribe. Queue incoming writes (copy max 20 bytes) into application task; call esl_link_write, never block the stack task or call from interrupt. Respect notification backpressure. Notify callback must copy or take ownership according to vendor APIs, not retain temporary pointer. On accepted send return true; transient failure returns false and is retried by poll. Abort and disconnect on unrecoverable errors.
- Use a monotonic seconds source, sourced independently of wall time and continuously valid across low-power sleep. Call esl_link_poll at least once per second or schedule earliest required event; elapsed time must not be inferred from loop counts. Application state and callbacks serialized in one task.
- Display callback returns true only when a worker accepted the request; it may hold the frame pointer until completion. Worker performs verified power-up, write, busy wait and power-down; no blocking of BLE event loop. Set an explicit hardware timeout, discharge/power off safely, stop all reads from the frame before posting completion. Call esl_link_display_done once with success only after actual hardware completion, or with timeout/failure. Pass measured battery telemetry or NULL; never report simulated values on target.
- Use panel_map to stream bytes with a verified mapping without allocating a duplicate frame. Controller command and waveform are intentionally absent; do not use a guessed configuration.
- Confirm linker map (128 KiB flash, 20 KiB low-leakage SRAM; some cache RAM configurable). Check stack/heap high-water, battery brownout, RF settings, CCFG and flash/NV regions; do not carry over factory unique data or accidentally erase needed calibration/NV. Confirm programming image and recovery before flashing.

## Board evidence required / 所需实物资料

PCB identifier HS_EL5102_1M_56_01; MCU CC2640R2F; resolution documented as 212 × 104 black/white/red. Existing five-wire programming fixture is separate from the e-paper pins. The exact display flex code and controller are not confirmed. Complete the following *on the actual board unpowered*, using continuity and the chip package data sheet; confirm voltage and active polarity with controlled measurements. No default pin values are supplied.

| Signal | MCU DIO | Polarity/notes |
|---|---|---|
| EPD SDA (SPI MOSI) | TBD | trace |
| EPD CK (SPI clock) | TBD | trace |
| EPD CS | TBD | trace |
| EPD DC | TBD | trace |
| EPD RST | TBD | trace |
| EPD BUSY | TBD | trace / active level |
| EPD power enable | TBD | verify switch and voltage rails |
| LED / sensor / button | TBD | optional |
| Display flex part number / controller | TBD | photograph flex, then identify data sheet |
| Board supply / battery | TBD | measure actual voltage and topology |

Start with probe detection and read-only backup. Validate pins, then independent panel test pattern and waveform before a full app. Driver must fail closed until mapping is confirmed. Do not use guessed voltage/polarity or direct high-voltage panel rails. Protect the original image and device configuration.

## Acceptance gates

1. Pristine SDK example compiles; target app and stack link, linker map reviewed.
2. New firmware boots and advertises; service and notifications tested without display.
3. Confirm three monochrome/red/white patterns, corner orientation and current; no unsafe continuous power.
4. Test a compatible client handshake, 5512-byte upload, clock sync, timeout and reset recovery.
5. Test 08:00/22:00 boundaries, low power, battery measurement and multi-device numbering; only then distribute one verified firmware image.

Official device specifications: https://www.ti.com/product/CC2640R2F
Protocol implementation: [esl.c](../../src/esl.c).
