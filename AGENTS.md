# CAN-Simulator agent instructions

## 1. Scope

This ESP32-S3 generator produces test traffic for the Firebird Gateway.
Use only a dedicated, isolated bench bus. Never connect it to a vehicle
network. Read [STATUS.md](STATUS.md) before work and preserve stopped startup.

## 2. Development environment

Use ESP-IDF v5.5.6 in PowerShell at the repository root. Check
`idf.py --version` and the esp32s3 target. Preserve the native USB Serial/JTAG
console and 1000 Hz tick in [sdkconfig.defaults](sdkconfig.defaults).
Local IDE settings, build output and sdkconfig are machine-specific.

## 3. Hardware

The [README](README.md) specifies an SN65HVD230 powered at 3.3 V, common
ground, GPIO4 to D/TXD, GPIO5 from R/RXD and RS low for normal operation.
Verify the actual module, CANH/CANL, reference ground and termination before
testing. The documented bench uses 120 ohms at each end. Preserve the USB pins.

## 4. Cross-repository CAN compatibility

Before adding, changing or retiring any CAN ID or payload, coordinate with
Gateway and both the display and control repositories. Check affected senders
and receivers for ID width, frame type, DLC, byte order, field offsets,
units, sequence semantics and rollout compatibility. Record agreement and
related revisions in STATUS.md. Defer the protocol change if unresolved.

Preserve the current bench contract unless a coordinated change is approved.

| Mode | ID and format | Data |
|---|---|---|
| std | Standard 0x321 | 8 bytes |
| ext | Extended 0x18FF0321 | 8 bytes |
| mixed | Even sequence standard, odd extended | 8 bytes |
| rtr | Standard 0x321 | DLC 8, no data bytes |

Data frames carry the unsigned 32-bit sequence in bytes 0–3, least significant
byte first, followed by A5 5A C3 3C. The sequence advances per attempt,
including rejected attempts. Preserve single-shot TWAI no-ack operation.

## 5. Peripherals

Keep USB command handling responsive while TWAI is active. Preserve bounded
RX draining, TX alerts, error counters and bus-off reporting. This firmware
has no Gateway FRAM, GPS or ADC driver to configure.

## 6. Simulation isolation

**Simulation data must never contaminate production records.** Keep test
frames, captures, counters and derived values separate from production data.
Never seed, update, migrate or recover production records with simulator data.
Use disposable bench storage at receivers. If isolation or provenance is
uncertain, keep transmission stopped and report the uncertainty.

## 7. Firmware architecture

[main/main.c](main/main.c) owns the application. setup installs TWAI.
app_main polls the console, services CAN and yields one tick. Preserve one
outstanding transmission, zero TX queue length and nonblocking submission.
Keep attempts, accepted submissions, rejections and completion alerts distinct.
A successful no-ack transmission cannot establish receiver delivery.

## 8. Coding standards

Follow existing ESP-IDF C conventions. Check driver results, bound input
and work per loop, and make time units explicit. Avoid per-frame console
output that changes pacing. Explain any new dependencies.

## 9. Workflow

Inspect Git status, source and target branch before editing. Preserve unrelated
work, local configuration and generated artifacts. Keep changes focused.
Review the staged diff and report verification limits.

## 10. Build and verification

Use `idf.py set-target esp32s3` only for fresh setup. It regenerates configuration.
Run `idf.py build` for firmware changes. With flash authorization and a verified
port, use `idf.py -p <PORT> flash monitor`. Exit with Ctrl+].

For authorized isolated bench tests, check the following as applicable.

- Confirm stopped startup and correct version. Verify invalid commands fail.
- Match receiver bitrate. Reset bench counters while idle and start with a
  small finite run. Wait for both running=0 and pending=0 before comparison.
- Check each mode against an independent capture and Gateway counter deltas.
  Compare actual timing, ID, DLC, sequence, payload and errors.
- Verify stop during pending TX, reboot behavior and fault handling.
- Verify production records remain unchanged using isolated test fixtures.

### Performance testing

Test sustained traffic and controlled bursts separately. For each test, record
configured and measured frame rates, bitrate, frame format, test duration,
estimated bus utilization, transmission attempts, accepted submissions,
completed transmissions and receiver frame counts.

Never equate successful no-ack transmission with confirmed receiver delivery.

## 11. Console compatibility

Preserve lowercase, case-sensitive commands and CR/LF termination. Keep
`help` aligned with command dispatch. Allow status and stop while active.
Require idle state for configuration, reset or another run. Preserve the
distinction between finite attempts and continuous generation.

## 12. Versioning and mandatory status updates

Keep PROJECT_VER in [CMakeLists.txt](CMakeLists.txt) aligned with startup,
version, status and README text. **After any significant work, update STATUS.md
before declaring completion.** Include date, changes, verification evidence,
assumptions, unresolved issues and next steps. This includes testing,
documentation, protocol, configuration and workflow changes.

## 13. Protected operations

Obtain explicit authorization before flashing, erasing, starting physical
traffic, changing GPIOs or transmission safeguards, upgrading ESP-IDF,
committing or pushing. Never use a live vehicle bus.

## 14. Completion report

List changed files, checks and results. Separate source inspection, build
success and measured bench delivery. Confirm applicable cross-repository
coordination, simulation isolation and the mandatory STATUS.md update.

## Initial 0.8 CAN work and VS Code handoff

Read `docs/INITIAL_CAN_CONTRACT.md` before changing decoder or simulator data.
Both repositories now have V0.8.0 on `main` (merged 2026-12-23) and
use contract `tunes-20261218-a`. Preserve local work; create or select a
separate development branch for subsequent firmware changes.
Keep `main/tune_can.h` byte-identical between them. Run the host tests in both
repositories for contract changes. Preserve original benchmark mode, isolation,
listen-only Gateway behavior and simulation-only storage. ID1600 is raw and
uncalibrated; never label its fields as engineering units or use it for control.
Group3 AFR is deprecated; do not treat it as authoritative wideband feedback.
Display/control integration and TCU semantic decoding remain pending. Update
STATUS.md with changes, tests, exact remaining build/bench work, and peer branch
before each handoff. Avoid overwriting concurrent VS Code edits or force pushes.

## V0.8.1 branch handoff

On `feature/v0.8.1`, read [telemetry contract](docs/TELEMETRY_081_CONTRACT.md)
with the initial contract. Match peer branch and keep shared header and
contract byte-identical. Latest tune enables groups 0/2/3 only; added
optional frames are bench observations, not authorization to change the
ECU tune or publish a display protocol. Do not derive real accounting or
TCU control from these observations. Run peer tests, preserve main and
record ESP-IDF/physical verification separately.

## Authorized dedicated dashboard BENCH branch (2026-12-23)

Owner approved CAN1 dashboard, CAN2 MS3, CAN3 TurboLamik, and isolated
bench TX/RX support only. Read [DASH CAN contract](docs/DASH_CAN_082.md).
Maintain byte-identical dash_can.h and contract in all three branches.
No production origin frames, raw vendor forwarding, TCU controls or
change to persistent accounting. Gateway startup remains listen-only;
CAN1 bench TX requires explicit confirmation and timeout, CAN2/3 always
listen-only. SPEEDO CAN bench is opt-in, listen-only; preserve demo, preview,
artwork and exact display configuration. No physical flash or traffic by
this agent. Coordinate any new IDs/commands with affected repos; update
status and run all peer host tests after changes.
