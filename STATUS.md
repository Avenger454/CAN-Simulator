# CAN-Simulator development status

**2026-12-17 · Firmware 0.1.0 · Source baseline 3b36069**

The simulator generates CAN traffic for an isolated Firebird Gateway bench.
It starts stopped. **No hardware results were verified in this review.**
This documentation update establishes [agent instructions](AGENTS.md),
cross-repository coordination, simulation isolation and mandatory status updates.
No CAN definitions or firmware settings changed.

Section 10 now requires separate sustained and burst tests with sender and
receiver measurements for each run. No performance tests were run for this
documentation change. Throughput and delivery remain unverified.

## Build and hardware baseline

| Evidence | Finding |
|---|---|
| [Project](CMakeLists.txt) and [component](main/CMakeLists.txt) | can_simulator 0.1.0, single source file [main/main.c](main/main.c) |
| Existing local build metadata | ESP-IDF v5.5.6, esp32s3, project version 0.1.0 |
| [Tracked defaults](sdkconfig.defaults) | USB Serial/JTAG, secondary console disabled, FreeRTOS 1000 Hz |
| Local sdkconfig | 160 MHz CPU, 2 MB flash setting, DIO at 80 MHz, 115200 monitor setting |
| Local VS Code settings | COM13 selected. Verify the actual port before use. |
| [Wiring notes](README.md) | SN65HVD230, 3.3 V, GPIO4 TX, GPIO5 RX, RS low, 120 ohms at each bus end |

Local settings do not establish physical flash capacity, transceiver model,
wiring, termination or the version on a board. No fresh build, flash, serial
session or traffic test was performed. The source and local build metadata
agree on version. No tracked automated tests or bench captures were found.

## Implemented behavior

- TWAI starts in no-ack mode. Generation remains idle until commanded.
  Each frame is single-shot. The TX queue is disabled, one submission may
  be pending, and the loop drains up to 16 received frames without decoding.
- Defaults are 500 kbps, 10 attempts/s and standard frames. Supported
  bitrates are 125, 250, 500 and 1000 kbps. Target rate is 1–1000 attempts/s.
- Standard ID 0x321 and extended ID 0x18FF0321 carry a little-endian 32-bit
  sequence and A5 5A C3 3C. Mixed mode uses sequence parity. RTR uses the
  standard ID with DLC 8 and no payload.
- USB console uses 1024-byte RX and TX buffers and accepts up to 95 printable
  characters per line. Commands are case-sensitive.

| Command | Effect |
|---|---|
| `help`, `version`, `status` | Show syntax, firmware or state, counters and available driver diagnostics |
| `start`, `count N` | Continuous run or 1–1000000 attempts |
| `stop` | Stop scheduling. An outstanding frame may still finish. |
| `bitrate N`, `rate N`, `mode std/ext/mixed/rtr` | Configure while stopped with no pending transmission |
| `reset` | Clear application counters, sequence and finite-run state while idle. Driver counters remain separate. |

## Outstanding issues and verification priorities

1. **Delivery is unverified.** A finite run counts attempts, including rejected
   submissions. The completion message can precede the last alert. Wait for
   pending=0 and compare attempts, submitted, rejected, tx_ok and tx_failed
   with an independent capture and Gateway counters. A no-ack success alone
   cannot establish reception. Sequence gaps can originate at the sender.
2. **Timing is unmeasured.** The loop yields one tick, waits for pending TX
   and schedules each deadline from the current time. Measure actual intervals
   and throughput at low and high target rates across all four modes.
3. **Fault handling needs verification.** Bus-off clears running and pending
   and requests a reboot, but leaves ready set. A missing completion alert
   has no explicit pending timeout. Test on an isolated fixture and assess
   whether restart should be blocked until successful driver recovery.
4. **Version text is duplicated.** Startup, status and version embed V0.1.0.
   Check them against PROJECT_VER at release. Add regression coverage for
   command bounds, sequence encoding, mixed parity and finite-run accounting.

## Next bench run

Verify isolation, wiring and receiver bitrate first. After authorization,
record startup status, reset idle application counters and try a finite
10-attempt standard run at the defaults. Capture both endpoints, timestamps,
driver error deltas and firmware revisions. Compare with the expected sequence
0 through 9 if all attempts succeed. Keep test data out of production records.
Expand to the other modes and bitrates once the baseline is understood.
