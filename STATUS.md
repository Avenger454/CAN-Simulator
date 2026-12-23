# CAN-Simulator development status

## 2026-12-23 · Dedicated dashboard CAN BENCH

Branch `feature/v0.8.2` from `d500cf23afa110856839d51c4c5e2703a43aa98e`. Owner approved CAN1 dashboard,
CAN2 MS3, CAN3 TurboLamik and isolated bench-only transmitter/receiver
development. [Shared contract](docs/DASH_CAN_082.md) defines dedicated
standard IDs 0x500/501/502, 500 kbps, mandatory BENCH marker, independent
validity, per-ID sequence, explicit expiry and two separate bench buses.
Gateway and Simulator V0.8.2; SPEEDO matching CAN branch.
Waveshare XC-family official schematic/page 2 PCB layout verifies GPIO4/5
are on expansion header; preserve historical SPEEDO TX5/RX4, physical
board/silkscreen still needs local inspection. Previous branches unchanged.

Gateway default listen-only; confirmed temporary CAN1 no-ack single-shot
bench session stops on command, 120 s deadline, TX failure/timeout/bus
off, restoring listener if driver permits. CAN2/3 listen-only unchanged.
Gateway publishes CAN2 fresh MS3 VSS/MAP-minus-baro, and only existing
SIM trip/odo snapshots. Simulator adds DASH profile and dropout; old
profiles unchanged. SPEEDO opt-in receive-only build accepts marked bench
frames, ages independently, discards overflow/backlog, retains approved demo.

Host C regression suites passed, including exact bytes, driver-stub mode
switching/fault handling, receiver validation/backlog, old demo/profile
behavior, and pure cross-repo end-to-end integration. Tested file content
does not establish ESP-IDF compilation or physical timing/throughput.
No flash, physical traffic, sensor calibration, rendered pixels/FPS,
saved config, storage format, vehicle tune, control or real mileage change.
Owner should test the direct simulator-to-SPEEDO path then the isolated
two-bus Gateway path. Other gauge/control repos reviewed; no active wire
transport there; no modifications to those repos. The older Drive registry
still records RS485; contract supersedes it. Future production origin,
source selection and control/page IDs are explicitly deferred.


## 2026-12-23 · V0.8.1 development branch

Branch `feature/v0.8.1` from main `f3d889d220d8eef885978fbac69177313bacf014`; peer
`Avenger454/Gateway` same branch. Main remains V0.8.0.
Contract `tunes-20261223-b`: [telemetry contract](docs/TELEMETRY_081_CONTRACT.md).
MS3 group 1/13/31/42/53/59 optional observations at documented vendor
IDs, independent group freshness and RAM clear on Gateway; eight synthetic
MS3-only scenarios and dropout slot accounting on Simulator. Current tune
enables only 0/2/3; no real ECU settings changed. Raw ID1600 and legacy
benchmark payloads unchanged. Shared header and contract remain identical.

Validation: host C tests on both repositories passed, including independent
literal optional frames, malformed/stale handling, all scenario encodings,
fake driver scheduling/finite counts/idle guards, original profile regression,
and cross-repository real decoder with simulator fixtures across three logical
buses. ESP-IDF 5.5.6 unavailable in the host environment; firmware build,
flash, on-wire timing/delivery, actual sensor calibration and physical
validation remain pending. No hardware activity, saved timing, GPIO, FRAM
layout, tune files, or downstream wire protocol changed.

Next: checkout matching branches and build/flash locally; follow the
contract's cruise/dropout bench checks and replay original benchmark.
Confirm optional group definitions using current firmware capture before
enabling in a copied ECU tune. Follow-up gauge integration requires an agreed
downstream contract; TCU interpretation/control and real accounting deferred.


## 2026-12-23 · V0.8.0 merged to main

The owner reported validation and confirmed V0.8.0 running on both the Gateway and CAN-Simulator, then authorized merging. [PR #1](https://github.com/Avenger454/CAN-Simulator/pull/1) merged the existing feature/v0.8 firmware revision `0e6489c0510c573a1e0f2c915536436e004b56b9` into main at `24647e841bbef061d6e0e98a1aa7b9a385eea910`. The peer's [PR #6](https://github.com/Avenger454/Gateway/pull/6) merged at `1c665224db999d34ff8dead89b04a6144d8917fc`. Both main branches now declare PROJECT_VER 0.8.0. The shared contract `tunes-20261218-a` and byte-identical `main/tune_can.h` were verified on both main branches after merging.

The bench, MS3 and tunes-raw profiles are now on main. Stopped startup, isolated bench use, no-ack single-shot behavior and the original sequence benchmark are retained.

Verification: prior host-test evidence is retained below. No fresh build, flash, physical traffic, serial capture, or new FRAM test was performed during the merge. No new test logs or running-image hashes accompanied the owner's confirmation; this is a user-confirmed bench baseline, not independent vehicle qualification. No GPIO, firmware settings, CAN definitions, tune files or persistent-storage layouts were changed during the merge or this documentation update.

Next: synchronize local main branches in VS Code after preserving any local work. Continue verified MS3 and TCU message decoding; ID1600 is still raw and uncalibrated, legacy AFR is diagnostic only, and display/control integration and real vehicle accounting remain pending. Preserve simulator isolation and regression checks. Historical status entries below describe their recorded revisions, not the current main version.

## 2026-12-18 · Initial 0.8 tune CAN implementation

Branch `feature/v0.8`, starting revision `d26943b`. Peer repositories are
`Avenger454/Gateway` and `Avenger454/CAN-Simulator`, both `feature/v0.8`.
Contract: `tunes-20261218-a`; see [CAN contract](docs/INITIAL_CAN_CONTRACT.md)
for tune hashes, provenance, frame table, console examples and handoff sequence.

Created matching feature/v0.8 from main; PROJECT_VER is 0.8.0 and runtime version comes from the app descriptor. Added idle-selected profile bench/ms3/tunes-raw. Default remains stopped benchmark mode. Existing no-ack, single-shot, one-pending-frame behavior and sequence benchmark remain unchanged.

MS3 advanced realtime base is **1536**, not default 1520 or dash 1512.
Groups 0/2/3 are supported. ID1600 remains **raw and uncalibrated**: matching
MS3 CANADC11/12/13 receive fields does not prove TCU units or encoding.
TCU v2 is disabled in the reviewed tune; no v2 frames or torque-control actions
were added. AFR in MS3 group3 is deprecated and diagnostic only. Authoritative
AFR, speed, semantic gear/temp/torque, dynamic shift scenarios, display transport
and control integration are follow-up work. No tune files were modified.

Validation performed in Linux host environment:

- Gateway C11 tests passed with -Wall -Wextra -Werror -pedantic: literal vendor
  frames, byte order, signed temperatures, scaling, malformed DLC, timestamp
  ordering, unrelated IDs, extended/RTR rejection, three-bus isolation and expiry.
- Simulator fixture tests passed: 200-frame allocation, exact expected bytes,
  MS3-only profile and sequence wrap. Real command/scheduler source also passed
  with a fake TWAI driver: stopped default, idle/pending guards, finite runs,
  raw profile, original mixed benchmark, stop and invalid commands.
- Shared contract headers are byte-identical. Cross-repo fixture/decoder tests
  passed; git diff --check passed.
- ESP-IDF is absent in this environment. **Firmware build NOT run.** Host
  stubs do not validate SDK integration, electrical timing or on-wire delivery.
- No flash, serial session, physical traffic, FRAM writes or hardware tests.

Next in VS Code: save local edits, fetch/pull feature/v0.8 in BOTH repositories,
review the contract and run idf.py build under ESP-IDF 5.5.6/esp32s3 before
flashing. Then use the authorized isolated bench to compare per-ID counts and
freshness on all three Gateway buses. Disable the sequence benchmark validator
for vehicle payloads. Retain benchmark regression as a separate profile.

Coordination scope: both sender/receiver implementations in this change share
the exact contract. SPEEDO main protocol-loader tree and DashControl_S3 README
were reviewed for downstream scope; no display/control message is introduced.
SPEEDO main MegaSquirt JSON uses base 1520 and labels legacy AFR as lambda;
it is not compatible with this tune without a separate reviewed change.
DashControl_S3 main has no CAN protocol paths. Full downstream rollout is deferred.
All earlier hardware measurements below apply to their recorded revisions only.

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
