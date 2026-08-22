# System Architecture

```text
+---------------------------+
| CAN Traffic Simulator     |
| Automotive Frame Source   |
+-------------+-------------+
              |
              v
+---------------------------+
| CAN Frame Capture Layer   |
+-------------+-------------+
              |
              v
+---------------------------+
| CAN Decoder               |
| ID -> Signal -> Value     |
+-------------+-------------+
              |
              +--------------------+
              |                    |
              v                    v
+-------------------+    +----------------------+
| Message Filter    |    | Timing/Error Analyzer|
+---------+---------+    +----------+-----------+
          |                         |
          +------------+------------+
                       v
              +----------------+
              | Anomaly Engine |
              +--------+-------+
                       |
             +---------+---------+
             |                   |
             v                   v
       Console Dashboard      CSV Logger
```

## QNX-oriented deployment

The final QNX deployment should separate acquisition/simulation, decoding/analysis,
and presentation/logging into independently managed components where practical.
This supports process isolation and fault containment, while POSIX APIs keep the
implementation portable.
