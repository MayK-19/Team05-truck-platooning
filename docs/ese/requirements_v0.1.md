# System Requirements (DRAFT v0.1)

20 requirements: 15 Must, 5 Planned. Each member wrote the requirements of their own area, M5 consolidated.
All values are proposals and can be changed after review and simulation.

| ID | Requirement | Verification | Owner | Priority |
|---|---|---|---|---|
| REQ-SYS-01 | The leader truck shall be driver-controlled and the follower trucks driverless. The driver shall be able to override at any time. | Demo, test | M5 | Must |
| REQ-SYS-02 | The system shall support platoons of 2 to 5 trucks. | Test | M5 | Must |
| REQ-COM-01 | Each truck shall broadcast a BEACON at 10 Hz (±10 %) with truck ID, sequence number, timestamp, position, speed, acceleration and mode. | Unit test | M1 | Must |
| REQ-COM-02 | A receiver shall discard duplicated and out-of-order beacons using the sequence number, including wrap-around. | Unit test | M1 | Must |
| REQ-COM-03 | A follower shall detect communication loss if no valid beacon from its predecessor arrives within 300 ms, measured with a monotonic clock. | Unit and timing test | M1 | Must |
| REQ-COM-04 | Join and leave shall use a request/acknowledge handshake decided by the leader, with up to 3 retries at 200 ms. | Sequence test | M1 | Must |
| REQ-COM-05 | An EMERGENCY_BRAKE shall be sent 3 times and forwarded once by each follower, reaching all trucks within 100 ms per hop. | Timing test | M1 | Must |
| REQ-CTL-01 | In CACC mode the desired gap shall be d0 + h*v (d0 = 5 m, h = 0.8 s), with steady-state gap error up to 1 m. | Simulation | M2 | Must |
| REQ-CTL-02 | The gap shall never fall below 3 m in the defined scenarios, including leader emergency braking and link loss. | Simulation | M2 | Must |
| REQ-CTL-03 | On communication loss the truck shall switch to ACC (radar only) within one control cycle and use h = 1.6 s. | State machine test | M2 | Must |
| REQ-CTL-05 | The platoon shall be string stable: the gap error amplitude shall not grow from truck to truck. | Simulation, analysis | M2 | Must |
| REQ-TIM-01 | The control task shall run at 50 Hz with a deadline of 20 ms, and the task set shall be schedulable under RMS or EDF with measured WCETs. | WCET and schedulability analysis | M3 | Must |
| REQ-SYN-01 | The monitor shall read a consistent snapshot of the truck state, and the shared state shall be free of data races. | Concurrency test, ThreadSanitizer | M3 | Must |
| REQ-PRF-01 | The sequential, Pthreads and OpenMP versions shall produce identical results for the same scenario. | Comparison test | M4 | Must |
| REQ-SAF-01 | If the radar fails, the truck shall request a driver handover and brake safely. | Fault tree, test | M5 | Must |
| REQ-COM-06 | Messages with invalid CRC, wrong platoon ID or unknown sender shall be discarded. EMERGENCY_BRAKE shall be accepted only from a known platoon member. | Defect test | M1 | Planned |
| REQ-CTL-04 | Acceleration shall be limited to -6 to +2 m/s^2 and jerk to 3 m/s^3, except in emergency braking. | Unit test | M2 | Planned |
| REQ-CTL-06 | The truck shall return to CACC only after 3 consecutive valid beacons, and request a driver handover after 10 s in degraded mode. | State machine test | M2 | Planned |
| REQ-PRF-02 | The scalability experiment shall cover up to 10 000 simulated trucks and 1, 2, 4, 8 threads, using the median of at least 10 runs with hardware and compiler flags documented. | Benchmark | M4 | Planned |
| REQ-VER-01 | At least 5 unit tests (traced to requirements), 5 defect tests and 3 component/interface tests shall be defined and executed with reproducible scenarios. | Test report | M4 | Planned |

## Scope
- Software simulation only. No physical prototype. Mapping to prototype hardware is a documented table (optionally simulated in Tinkercad), to be confirmed with the stakeholders.
- Longitudinal control only (speed and gap), straight road, speed up to 25 m/s.
- Out of scope for now: lateral control, security, leader takeover, jerk limiting in the first prototype.

## Candidate requirements for Sprint 2 (not yet accepted)
Radar plausibility check, watchdog for the control task, monitor period, HMI information for the driver.
