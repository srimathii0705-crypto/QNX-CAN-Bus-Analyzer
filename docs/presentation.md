# PPT CONTENT — QNX Automotive CAN Bus Analyzer

## Slide 1 — Title
QNX Automotive CAN Bus Analyzer
Software-Only Simulation and Analysis

## Slide 2 — Problem
Automotive CAN networks generate continuous real-time messages.
Manual inspection makes faults difficult to identify.

## Slide 3 — Objectives
Decode, filter, analyze timing, detect anomalies, visualize and log CAN traffic.

## Slide 4 — Architecture
CAN Simulator -> Decoder -> Analyzer -> Anomaly Engine -> Dashboard/Logger

## Slide 5 — CAN Signals
Speed, RPM, coolant temperature, brake status, battery voltage.

## Slide 6 — Fault Detection
RPM abnormality, overheating, abnormal voltage, excessive speed and timing issues.

## Slide 7 — QNX Relevance
The final deployment targets QNX SDP 8.0 and can use process isolation and
POSIX-oriented APIs for a robust real-time embedded architecture.

## Slide 8 — Testing
Ten functional tests cover decoding, anomaly detection, logging and build behavior.

## Slide 9 — Result
Injected faults are detected and written to the analysis log.

## Slide 10 — Future Work
Real CAN interface, DBC decoding, graphical dashboard and ML anomaly detection.
