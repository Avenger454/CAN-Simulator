> Development branch `feature/v0.8`: firmware **0.8.0**. See the initial CAN support section and STATUS.md; older baseline notes below describe 0.1.0.

# CAN-Simulator V0.1.0
ESP32-S3 bench traffic generator for the Firebird gateway. ESP-IDF 5.5.6.
Wire SN65HVD230 VCC to 3.3V, GND to GND, D/TXD to GPIO4, R/RXD to GPIO5. Ensure RS is low for normal operation. Connect CANH/CANL and appropriate CAN reference ground. Terminate both ends with 120 ohms (60 ohms total unpowered).
Dedicated bench bus only, never connect this generator to a vehicle network. TWAI no-ack mode; single-shot frames prevent automatic retries. Startup stopped.
Build: idf.py set-target esp32s3; idf.py build; idf.py -p COMx flash monitor.
Commands: help, version, status, start, stop, bitrate 125/250/500/1000, rate 1..1000, mode std/ext/mixed/rtr, count 1..1000000, reset.
Stop before changing bitrate, rate, mode or resetting statistics. count N starts a finite run of N transmission attempts. start runs continuously. Standard ID 0x321, extended ID 0x18FF0321. Mixed alternates standard/extended. RTR uses standard ID and DLC 8, no payload. Data bytes 0..3 sequence little-endian, bytes 4..7 A5 5A C3 3C. Sequence starts at zero. Status distinguishes submitted frames, TX success alerts and failed attempts. A no-ack TX success does not prove reception. Compare gateway counts with simulator statistics. Rates are target rates, not guaranteed wire throughput.

## Initial 0.8 CAN support

See [initial CAN contract and bench commands](docs/INITIAL_CAN_CONTRACT.md).
Use `feature/v0.8` in Gateway and CAN-Simulator together. Host tests:
`python tests/run_host_tests.py`. ESP-IDF build and hardware checks remain
required; host tests do not establish on-wire reception.
