# QNX Automotive CAN Bus Analyzer

## Abstract
This project presents a CAN Bus Analyzer designed to monitor and analyze Controller Area Network (CAN) communication in an automotive environment. The system processes CAN frames, decodes message identifiers and data fields, and detects abnormal or potentially faulty communication patterns. It provides a structured representation of CAN traffic and records detected alerts for further analysis. The project is designed with portability toward the QNX operating system and focuses on demonstrating automotive communication monitoring, signal interpretation, and fault detection.

## Problem Statement
In modern automotive systems, multiple electronic control units communicate with each other through the CAN bus. Monitoring this communication is important for identifying incorrect messages, abnormal signal values, and potential communication faults. Manual analysis of large amounts of CAN traffic is difficult and time-consuming. Therefore, a software-based CAN Bus Analyzer is required to capture, decode, monitor, and analyze CAN messages while identifying abnormal communication patterns and generating useful diagnostic information.

## Objectives
The main objectives of the CAN Bus Analyzer project are:

1.To monitor CAN bus communication and process incoming CAN frames.
2.To decode CAN message identifiers and data fields.
3.To identify abnormal or potentially faulty CAN communication patterns.
4.To generate alerts when predefined fault conditions are detected.
5.To maintain a record of detected alerts for further analysis.
6.To provide a simple and structured output for analyzing CAN traffic.
7.To design the application with portability toward the QNX operating system for automotive applications.

## CAN Signals
The CAN Bus Analyzer processes the information contained in CAN frames. Each frame consists of a CAN identifier and a data field containing the transmitted bytes. The analyzer uses the identifier to determine the message type and interprets the associated data to monitor relevant signals.

The important parameters considered during analysis include:

1.CAN ID – Identifies the CAN message.
2.DLC (Data Length Code) – Indicates the number of data bytes in the frame.
3.Data Bytes – Contains the actual transmitted signal information.
4.Timestamp – Indicates when the CAN frame was received or processed.
5.Signal Value – Represents the decoded value used for monitoring.
6.Status – Indicates whether the received message is normal or associated with a detected fault.

## Fault Detection
The CAN Bus Analyzer includes fault detection logic to identify abnormal CAN communication. The analyzer compares received message information and decoded signal values against predefined conditions. When an abnormal condition is detected, the system generates an alert that can be reviewed for diagnostic purposes.

The fault detection process includes:

1.Receiving and processing the CAN frame.
2.Extracting the CAN identifier and data bytes.
3.Decoding the required signal information.
4.Comparing the signal values with predefined conditions.
5.Generating an alert when an abnormal condition is detected.
6.Recording the detected alert for further analysis.

This approach helps demonstrate how CAN communication can be monitored for potential faults in an automotive environment.

## Software Architecture
The CAN Bus Analyzer is organized into multiple functional components. The input component receives or generates CAN frames, while the decoding component extracts the CAN ID, DLC, and data bytes. The analysis component interprets the received information and checks for abnormal conditions. The alert component reports detected faults, and the logging component stores relevant diagnostic information.

The overall processing flow is:

CAN Input → Frame Processing → Signal Decoding → Fault Detection → Alert Generation → Logging / Output

The software is implemented using C++ and is structured to support portability to a QNX-based automotive environment.
## Results
The CAN Bus Analyzer was developed to demonstrate CAN frame monitoring, message decoding, abnormal-condition detection, and diagnostic logging. The application output provides information about CAN traffic and detected events, allowing the communication data to be reviewed in a structured manner.

The following screenshots document the observed application output:

Screenshot 1: CAN Analyzer application startup.
Screenshot 2: CAN message decoding and displayed CAN frame information.
Screenshot 3: Detection and display of an abnormal condition or alert.
Screenshot 4: CAN traffic and analyzer output.
Screenshot 5: Generated CSV alert log.
Screenshot 6: Final CAN traffic or analysis summary.

These results demonstrate the intended monitoring and analysis workflow of the project. QNX SDP 8.0 runtime validation is considered a separate deployment and validation step and should not be claimed until the application has been executed and verified on a QNX target or QNX environment.

## Limitations
The current implementation has some limitations. The application has primarily been developed and evaluated in a local development environment, and complete runtime validation on QNX SDP 8.0 has not yet been performed. The CAN input used for demonstration may be simulated rather than obtained from a physical CAN interface. The fault detection rules are based on predefined conditions and may not represent every possible real-world automotive fault. Additional testing with real CAN hardware and a QNX target is required for complete automotive validation.

## Future Enhancement
The project can be further enhanced by deploying and validating the application on QNX SDP 8.0 and integrating it with a physical CAN interface. Future improvements can include support for real-time CAN traffic, configurable fault-detection thresholds, advanced signal decoding, graphical visualization of CAN data, improved diagnostic logging, and integration with automotive testing and debugging tools. The system could also be extended to support additional CAN-based diagnostic protocols and automated fault analysis.
