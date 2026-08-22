# Test Plan

| ID | Test | Expected Result |
|---|---|---|
| T01 | Decode speed frame 0x100 | Correct km/h value |
| T02 | Decode RPM frame 0x101 | Correct rpm value |
| T03 | Decode temperature 0x102 | Correct Celsius conversion |
| T04 | Detect RPM > 7000 | RPM ABNORMAL alert |
| T05 | Detect coolant > 115 C | OVERHEAT alert |
| T06 | Detect battery < 10.5 V | BATTERY VOLTAGE ABNORMAL |
| T07 | Detect speed > 240 km/h | SPEED OUT OF RANGE |
| T08 | Generate CSV log | can_log.csv created |
| T09 | Count frames by CAN ID | Summary displayed |
| T10 | Build with C++17 | Executable generated |

## QNX validation to perform when SDP 8.0 is available

1. Transfer source to QNX development target/VM.
2. Compile using the QNX SDP 8.0 compiler/toolchain.
3. Run the executable on QNX.
4. Capture terminal output.
5. Confirm CSV creation.
6. Record execution timing.
7. Document the QNX process/thread model used by the final deployment.
