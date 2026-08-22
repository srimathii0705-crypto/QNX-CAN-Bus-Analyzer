# QNX Automotive CAN Bus Analyzer

A software-only simulation and analysis project based on the QNX university project brief.
The application simulates automotive CAN traffic, decodes frames, filters messages,
performs timing/error analysis, and detects abnormal traffic patterns.

## Important QNX note
The supplied project brief requires the completed project to run on QNX SDP 8.0.
This package is written in portable C++17/POSIX style and is intended to be compiled
and validated on QNX SDP 8.0 when a QNX development environment is available.
This delivery does not claim that QNX runtime validation has already been performed.

## Features
- CAN frame simulator
- CAN frame encoding/decoding
- Message filtering
- Message period/jitter analysis
- Timeout detection
- Repeated-frame anomaly detection
- Sensor-value anomaly detection
- CSV logging
- Console dashboard
- Unit-test style checks

## Build
On a C++17 environment:
    g++ -std=c++17 -O2 src/main.cpp -o can_analyzer

Run:
    ./can_analyzer

The source intentionally uses standard C++/POSIX-friendly constructs so that the
platform-specific build/run step can be completed on QNX SDP 8.0.

## Simulated CAN IDs
0x100 Vehicle speed
0x101 Engine RPM
0x102 Coolant temperature
0x103 Brake status
0x104 Battery voltage

## Project alignment
The project implements the core software elements requested by the supplied brief:
capture/simulation, decoding, visualization, filtering, timing analysis, and
pattern-based problem identification.
