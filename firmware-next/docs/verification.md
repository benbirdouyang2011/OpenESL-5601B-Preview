# Verification record — 2026-12-17

Native Linux x86-64 GCC build: C99, -Wall -Wextra -Werror -pedantic -O2.
`make clean test`: PASS, 8 test groups.
`ASAN_OPTIONS=detect_leaks=0 make sanitize`: PASS, address and undefined-behavior sanitizers; leak checker disabled because sandbox runs under ptrace. The core uses no heap.
Native sizeof(esl) = 5600 bytes including single 5512-byte image frame. This is not target linked RAM/flash usage; TI BLE stack, worker, platform, and RTOS are additional.

Groups: profile and published CRC vector; clock/UTC+8 scheduling and measured telemetry; full two-plane image and one-plane label; malformed packets, abort, expiry, disconnection and capability filtering; display failure/timeout; rendered plane invariants; transport notification backpressure/session isolation; explicit panel-byte orientation/polarity mapping.

Not performed: SDK build, target linker map, flash, physical e-paper, real BLE, real current/ADC measurements or existing-browser device interoperability. No production firmware image is emitted.
