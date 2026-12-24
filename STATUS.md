# CAN-Simulator development status

## 2026-12-24 - Main baseline and next development phase

All four local main branches advanced to bench-integration-2026-12-24
(Gateway 5b133f6, CAN-Simulator 87f8a2c, SPEEDO d5f2b08, DashControl
5b6cdb3). Only documentation changed after the tag. The tested firmware,
local configurations and CAN contracts remain unchanged. No new hardware
test or flash. The next development phase is 0.9.0. Carry forward the
CAN2 zero-header investigation and repeat the endurance test on soldered
hardware. Keep the tagged bench baseline available for comparison.

## 2026-12-24 - Four-device integration baseline

Local tag bench-integration-2026-12-24. Pre-baseline source revisions:
Gateway feature/v0.8.2 3916384, CAN-Simulator feature/v0.8.2 78d2395,
SPEEDO feature/speedo-dash-control 683cabf, DashControl feature/dash-control-can
d49900f plus the tested panel, touch and CAN changes. See Gateway
docs/BENCH_INTEGRATION_2026-12-24.md for flags, wiring and image hashes.
All four host suites passed with Zig. The combined test passed using
temporary peer source copies and a single byte-identical dash_can.h.
Shared telemetry and page headers and their dashboard contracts match.
Local IDF 5.5.6 images passed checksum and validation hash checks.
No rebuild, flash or new traffic in this review. Archive includes effective
build configs separately from Git. Retest the 13 excess raw CAN2 counts
on soldered hardware. Breadboard contact issues remain unconfirmed.

## 2026-12-24 - Segmented simulated endurance and page control

Gateway 0.8.2 COM12 and simulator 0.8.2 COM13 on isolated CAN2.
SPEEDO 683cabf COM8 and DashControl on isolated CAN1. Both 500 kbps.
15 individually started 120 s Gateway bench sessions with gaps, 30 min
cumulative. All deadline stops restored listen-only ESP_OK. No auto re-arm.
Simulator drive target 180 slots/s, about 167/s before suppression.
Estimated CAN2 utilization 3.7-4.5% before suppression and CAN1 0.6-0.8%
at 111-135 bits/frame. Each dropout suppressed group 31 after 3 s
and included a separate ~7 s simulator stop and restart. SPEEDO showed
F -> C -> F in all three, then 0 after every session. Sampled status
does not establish exact expiry latency, physical rendering or FPS.

Simulator attempts = submissions = TX successes = 298305. No failures
or rejections. CAN2 nine expected group counters total 308310 including
10005 prior cruise frames. Raw RX increased 298318, 13 extra. Final
zero_checks=zero_pending=13, zero_rejected=0. Counts correlate, cause
unconfirmed. No new suspect reads, SPI errors, overflow or queue drops.
Investigate ID 0/DLC 0 reads with independent capture before changing
MCP validation. No claim of exact raw CAN2 agreement.

Gateway CAN1 TX successes and SPEEDO accepted totals both 49865
(35571 dynamics, 7149 trip, 7145 odometer). No new malformed, duplicate,
jump or flush counts. Seven alternating page changes seq 6-12 during
session 15. Gateway CAN1 RX rose 14 to 21. COM9 left closed.
Simulator stopped, pending=0, drive/cruise restored. Gateway TX inactive.
No firmware or persistent settings changed. Isolated simulation only.

| Run | Scenario | Simulator TX | CAN2 raw | Gateway TX | SPEEDO accepted |
|---:|---|---:|---:|---:|---:|
| 1 | idle | 20540 | 20540 | 3323 | 3323 |
| 2 | accel | 20538 | 20540 | 3324 | 3324 |
| 3 | cruise | 20538 | 20539 | 3324 | 3324 |
| 4 | shift | 20538 | 20538 | 3321 | 3321 |
| 5 | dropout | 17284 | 17284 | 3329 | 3329 |
| 6 | idle | 20540 | 20540 | 3324 | 3324 |
| 7 | accel | 20538 | 20539 | 3322 | 3322 |
| 8 | cruise | 20539 | 20539 | 3324 | 3324 |
| 9 | shift | 20536 | 20537 | 3325 | 3325 |
| 10 | dropout | 17282 | 17282 | 3329 | 3329 |
| 11 | idle | 20537 | 20538 | 3321 | 3321 |
| 12 | accel | 20539 | 20542 | 3323 | 3323 |
| 13 | cruise | 20537 | 20538 | 3321 | 3321 |
| 14 | shift | 20537 | 20539 | 3324 | 3324 |
| 15 | dropout | 17282 | 17283 | 3331 | 3331 |

## 2026-12-24 - Isolated simulated cruise and page switching

COM13 simulator 0.8.2 drive/cruise on CAN2, COM12 Gateway 0.8.2,
COM8 SPEEDO 683cabf and DashControl on separate CAN1, both 500 kbps.
Source stopped at 60.03 s. Target 180 slots/s, achieved ~167 frames/s.
10005 attempts, submissions and TX successes, 0 failed/rejected. CAN2
received 10005 with no new suspect reads, overflow or SPI errors.
Approximate utilization at 111-135 bits/frame: CAN2 3.7-4.5%, CAN1
0.6-0.8% at ~28 frames/s. CAN1 Gateway submitted and completed 1797,
0 failed/rejected. SPEEDO accepted 1282 dynamics + 258 trip + 257 odo,
0 malformed, duplicates or jumps. Six page changes seq 0..5, four during
cruise and two after dynamics expired. Validity F -> C -> 0. Status
sampling does not prove exact expiry latency or displayed values.
Simulator stopped, pending=0. Gateway stop/listen-only ESP_OK, TX inactive.
No COM9 reopen, firmware changes or vehicle validation. Simulator left
in stopped drive/cruise profile.
Owner confirmed speed, vacuum and needle movement looked correct during
simulated cruise. Visual check only. No independent calibration or FPS measurement.

## 2026-12-23 - SPEEDO visual and segmented endurance checks passed

Patched Gateway 0.8.2 (9F8350AAFB8C, base 324ffeb) and simulator
78d2395 on feature/v0.8.2, SPEEDO bench a8dc76d on feature/speedo-can.
Two isolated 500 kbps buses. Synthetic cruise, idle, accel, shift,
group 31 dropout, source interruption and cruise recovery. CAN2 received
18180/18180, SPEEDO 3159/3159. Owner visually confirmed both pages and
needles including signal loss and recovery. No FPS/CPU measurement.

Separate endurance run with cruise at 180 target source slots/s. Fifteen
individually started 120 s dashboard sessions, 30 minutes cumulative with
gaps, no continuous 30-minute TX claim. Gateway uptime restarted between
early serial connections. Ports held open for sessions 4 through 15.
Each session included 12 live can all requests. Simulator sent 22500
per session including lead-in and tail. CAN2 received 337500/337500,
peak reported service gap 3311 us. No reported MCP overflow, queue drop
or SPI error. One suspect read on unused CAN3 in session 2, cause unknown.
SPEEDO accepted 49183/49183 dashboard frames (35089 dynamics, 7048 trip,
7046 odometer). No new malformed frames, duplicates, sequence jumps or
backlog flushes. All 15 deadline stops restored listen-only ESP_OK and
SPEEDO expired. Simulator stopped bench rate 10, pending zero.
No code, build or flash changes. Monitor CAN3 before loaded testing.
Wire latency, precise expiry timing and real vehicle behavior unverified.

## 2026-12-23 - Patched Gateway dashboard test with live reports passed

Gateway local 0.8.2 patch (image 9F8350AAFB8C) atop 324ffeb and simulator
78d2395 on feature/v0.8.2, SPEEDO a8dc76d on feature/speedo-can.
Two isolated 500 kbps buses. Synthetic cruise at 180 target slots/s,
3240 frames then 1440 after idle. CAN2 received all 4680 including
during 12 periodic reports and repeated can all commands. No overflow,
queue warnings, SPI errors or queue drops. CAN2 max gap 2404 us.
CAN3 suspect reads remained at one from baseline. Gateway completed
813 CAN1 TX. SPEEDO accepted 579 dynamics, 117 trip and 117 odometer,
no new sequence jumps, duplicates or malformed frames. Validity F/C/F/0
confirmed expiry, recovery and final invalidation. Restored listen-only
ESP_OK, diagnostics off and simulator stopped bench rate 10, pending zero.
No build or flash. Visual behavior, precise expiry and endurance remain
untested in this run.

## 2026-12-23 - Two-bus retest after reported CAN1 termination correction

Gateway 324ffeb and simulator 78d2395 on feature/v0.8.2, SPEEDO a8dc76d
on feature/speedo-can. Owner reported correcting a 120 ohm reading on
CAN1. Final resistance not independently measured. Synthetic cruise at
500 kbps, 180 target source slots/s, periodic diagnostics off and full
MCP reports only during source idle. CAN2 received 3240 + 1440 of 4680
with no overflow or drops. CAN3 suspect reads stayed at seven from baseline.
SPEEDO accepted 573 dynamics, 116 trip and 116 odometer frames matching
805 completed CAN1 TX. No new malformed frames, duplicates or jumps.
Validity F/C/F/C/0 confirmed expiry and recovery. Gateway restored
listen-only, simulator stopped at bench rate 10 with pending zero.
No firmware changes, build or flash. No visual or exact timing check.
Live reporting issue still open. This run does not isolate termination
effects from the change in diagnostic timing.

## 2026-12-23 - Two-bus retest, repeatable CAN2 overflow

Gateway 324ffeb and simulator 78d2395 on feature/v0.8.2, SPEEDO a8dc76d
on feature/speedo-can. Initial idle counters showed CAN2 27 frames,
5 overflow events and 14 suspect reads before test traffic. Origin
unknown. With a clean baseline, isolation passed 0/360/0 on CAN1/2/3
and SPEEDO saw no simulator frames.

Three synthetic cruise trials at 180 target slots/s, 500 kbps. Each
CAN2 run received 3239/3240 then 1440/1440 after recovery. One overflow
per trial, RXB0 confirmed in trials 2 and 3. No queue drops or SPI errors.
Starting dashboard TX first in trial 3 did not prevent loss. Maximum
reported CAN2 service interval 22470 us. Cause not established.

Gateway CAN1 completed 941 + 941 + 1049 TX. SPEEDO accepted 2091 dynamics,
420 trip and 420 odometer frames, zero bad, duplicates or jumps. Validity
F to C to F to 0 confirmed source expiry, recovery and final expiry.
No exact expiry timing or visual verification. Restored CAN1 listen-only
ESP_OK, simulator stopped bench rate 10, pending zero. No build or flash.
Next compare equal CAN2 loads with dashboard disabled and trace service
gaps against overflow events before changing scheduling.

## 2026-12-23 - Isolation retest reached CAN3 instead of CAN2

Gateway 324ffeb and CAN-Simulator 78d2395 on feature/v0.8.2, SPEEDO
a8dc76d on feature/speedo-can. Simulator completed 360 cruise TX at
500 kbps with no rejects or TX failures. Only CAN3 accepted the nine
MS3 groups (40 each). CAN1 and CAN2 accepted none. SPEEDO reported
zero received or ignored frames. Gateway dashboard TX remained disabled.
Restored stopped bench profile at 10 fps, pending zero. No rebuild or
flash. Check simulator connection to the CAN2 MCP (CS10, INT14) and
repeat isolation before dashboard transmission and expiry tests.

## 2026-12-23 - SPEEDO bench enabled, isolation check failed

Gateway 324ffeb and simulator 78d2395 on feature/v0.8.2, SPEEDO a8dc76d
on feature/speedo-can. All standalone host suites passed. ESP-IDF 5.5.6
P4 build with SPEEDO_CAN_BENCH ON and SPEEDO_TELEMETRY_PREVIEW OFF
passed. COM8 application SHA-256
253B259773011F415CCF70B951B012CB974FA1231E68808B82BA82836124C01D.
Flash verified. SPEEDO a8dc76d-dirty (local status notes) reported
listen-only ESP_OK at 500 kbps. Local build cache retains bench mode.

Simulator drive cruise at 180 target slots/s. First run stopped after
330 TX when multiple channels showed fresh g42. SPEEDO ignored 330.
Confirmation run completed 360 TX, each CAN1/2/3 counted 360 with 40
per group, all expired after idle. Expected CAN2 only. Cause unknown.
Gateway TX never armed. Simulator restored stopped bench at 10 fps.
Check for bridged networks and repeat isolation test before CAN1 TX.
Dashboard reception, expiry, recovery and visual checks still pending.

## 2026-12-23 - Dashboard branch application flash verified

Gateway 324ffeb and CAN-Simulator 78d2395 on feature/v0.8.2, SPEEDO
a8dc76d on feature/speedo-can. Shared dashboard header and contract
matched. All ESP-IDF 5.5.6 builds and standalone host suites passed.
Gateway drive integration passed. SPEEDO cross-project integration hit
duplicate declarations with Zig and separate pragma-once headers. Both
paths passed using temporary copies resolving one identical header.
No firmware edits. Follow up on portable include guards across peers.

Esptool verified all application writes at 0x10000. SHA-256 below.

- COM12 Gateway 887183D02D795DE11E11B6BCB1C1B057A437DA5C57458E8639008F23462F5B69
- COM13 Simulator 9F359D2B70483CB5D9391A4D65199DF4D87BCE30E8E6C8F01C888A5563FD8736
- COM8 SPEEDO 2BE89893D2B818F50C9D5FC8F2F8CBF2BB29B66A193F7FACC7188F9ABB5AF340

Boot verified 0.8.2 on both S3 boards, dashboard TX inactive and
simulator stopped with zero attempts. P4 v3.2 reported SPEEDO a8dc76d,
32 MB flash and app_main returned. No physical traffic or visual test.
Verify display, board pins and isolated two-bus wiring before bench testing.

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
