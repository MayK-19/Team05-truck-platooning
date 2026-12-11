# Requirements

Values are first proposals and can change after testing.

| ID | The system shall ... | How we check it | Status |
|---|---|---|---|
| R1 | have a leader driven by a person and followers that drive automatically | Demo | Partly: leader follows a fixed script |
| R2 | work with 2 to 5 trucks | Test | Partly: run with 3 trucks (Pthreads and DDS) |
| R3 | keep a distance of 5 m + time gap × speed (time gap 0.8 s with messages) | Test | In code, not tested yet |
| R4 | never let the distance go below 3 m | Test | OK in one scenario |
| R5 | send a message from each truck every 100 ms (DDS topic `WirelessMsg`) | Timing test | In code (roughly 100 ms) |
| R6 | ignore old or repeated messages (message number) | Test | In code, not tested yet |
| R7 | use only the radar with time gap 1.6 s if no new message arrives for 300 ms | Test | In code, seen in demo |
| R8 | let a truck join or leave after asking the leader | Test | Planned |
| R9 | limit acceleration to between -6 and +2 m/s² | Test | In code, not tested yet |
| R10 | have no data races, and the monitor shall see data from one moment | ThreadSanitizer | OK: no warnings |
| R11 | give the same result with one or many OpenMP threads | Compare output | OK for 1, 2, 4, 8 threads |
| R12 | stop a follower safely if its radar fails | Fault tree, test | Partly: DDS version brakes to a stop if radar data is missing for 300 ms. Not tested in a script yet |
| R13 | not let the distance error grow from truck to truck (string stability) | Simulation | Planned |
| R14 | tell all trucks quickly when emergency braking starts | Timing test | Planned |
| R15 | exchange messages between trucks over DDS, with no central server, using best-effort delivery and keep-last-1 history | Demo, review of QoS settings | OK: 3 trucks as 3 programs run |

**In scope:** driving forward and braking on a straight road, up to 25 m/s, software simulation.

**Not in scope:** steering, security, replacing a failed leader, real hardware.
