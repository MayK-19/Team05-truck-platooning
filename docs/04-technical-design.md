# Phase 4 – Technical design and decisions

This page decides **how** the requirements of [Phase 2](02-requirements.md) are met. It contains no test results; those belong to Phases 6 to 8.

## 0. Decision overview

| ID | Question | Decision | Main reason | Alternative we did not choose |
|---|---|---|---|---|
| D1 | How do trucks exchange messages? | **DDS**, no broker | No single point of failure, QoS for timing, newest data wins | MQTT (needs a broker); see [README](../README.md#why-dds-and-not-mqtt) |
| D2 | Which data is sent? | Two topics: `WirelessMsg`, `RoadState` | Separate "radio" data from "radar" data | One combined message |
| D3 | How does a truck keep its distance? | Speed-dependent gap, simple proportional controller | We can understand and test it | Model predictive control |
| D4 | What happens when messages stop? | Switch to radar only (ACC) with a bigger gap after 300 ms | The radar alone is enough to drive safely | Stop at once |
| D5 | What happens when the radar data stops? | SafeStop: brake until standing | Old values cannot be trusted | Keep driving with the last value |
| D6 | How is a truck run? | One thread (Sprint 1 baseline) or one process (DDS) per truck; **no shared memory between trucks in the final design** | Real trucks have their own computers | One loop for all trucks |
| D7 | How is shared data protected? | Baseline: one mutex. Final design: none needed, only messages | Simple and safe for 3 trucks | One mutex per truck |
| D8 | What is OpenMP used for? | Only for a speed test with many trucks | A real platoon has 2 to 5 trucks, too small to gain | Using OpenMP for the platoon itself |
| D9 | What is the cycle time? | 100 ms for control and messages, 300 ms timeout | First proposal, to be checked in Phase 6 | Shorter cycle |

Daniel's written recommendation for the communication choice: [Truck_Platooning_Communication_Recommendation_EN.pdf](Truck_Platooning_Communication_Recommendation_EN.pdf).

## 1. Architecture of the final system

![DDS architecture](diagrams/dds_architecture.svg)

Every truck is its own program. It **writes** its data to topics and **reads** the topics of the truck in front. DDS delivers the data. There is no server, and the trucks find each other by themselves (discovery).

## 2. Communication design (D1, D2, D4)

### What does a truck need to know?

| Information | Where it comes from |
|---|---|
| Own speed and position | Own sensors (local) |
| Distance to the truck in front | Own radar (local) |
| Speed of the truck in front | Own radar (local) |
| Acceleration of the truck in front | **Message** from that truck (DDS) |

So a follower can still drive without messages. Messages let it react earlier and drive closer.

### Topics

`truck_id` is the **key**: it makes every truck its own object, so the data of different trucks does not overwrite each other.

| Topic | Content | When | Requirement |
|---|---|---|---|
| `WirelessMsg` | truck_id, message number (`seq`), acceleration | every 100 ms | R5, R6 |
| `RoadState` | truck_id, position, speed | every 100 ms | stands in for the radar (we have no real radar) |
| `JoinRequest` / `JoinAnswer` | truck ID, yes or no | when joining | R8 |
| `Leave` | truck ID | when leaving | R8 |
| `EmergencyBrake` | truck ID | at once | R14 |

When the link is broken, only `WirelessMsg` stops, like in reality.

### Quality of service (QoS)

| Setting | Decision | Why |
|---|---|---|
| Reliability | **best effort** | Old driving data is useless. Resending would only add delay. The next message comes in 100 ms anyway. |
| History | **keep last 1** | A reader only wants the newest value. |
| Deadline | 300 ms | DDS itself reports "no new data for 300 ms". This is the rule of R7 as a setting. |
| Liveliness | to be decided | DDS itself reports that a truck is gone. |

### Message problems and reactions

| Problem | What the follower does |
|---|---|
| Message lost or late | Counts the cycles without a new message. After 3 (300 ms) it switches to radar only (ACC). |
| Message repeated or out of order | Its number is not higher than the last one, so it does not count as new. |
| Messages come back | Switches back when the next new message arrives. |
| Truck program stops | Its messages and its radar data stop. After 300 ms the follower switches to ACC and treats the radar as lost: SafeStop (D5). |

### Time and clocks

| Topic | Decision |
|---|---|
| Simulation time | cycle number × 0.1 s |
| Physical time | each truck waits until the next 100 ms tick (absolute time, so the cycle does not drift) |
| Logical order | the message number shows which message is newer |
| Timeout | each follower counts **its own** cycles, so trucks do not need the same clock |
| Clock synchronization (Cristian, Berkeley) | not needed for control; useful later to compare log files |
| Lamport clocks | could order events like two join requests; not needed yet |
| View of the whole platoon | nobody has it. Each truck sees only the front truck, and its data is up to one cycle old. |
| Network split | a truck that hears nothing keeps driving in ACC with a bigger distance |

## 3. Control behaviour (D3, D4, D5)

Code idea: `control()` in `platoon.h` (in the Sprint 1 baseline, git tag `baseline-sprint1`).

### How big should the distance be?

```
desired distance = 5 m + time gap × own speed
```

| Mode | Uses | Time gap | Distance at 20 m/s (72 km/h) |
|---|---|---|---|
| CACC | radar + messages | 0.8 s | 21 m |
| ACC | radar only | 1.6 s | 37 m |

**Why not a fixed distance?** 10 m may be fine when driving slowly but is too short at high speed.

### How much to accelerate or brake?

```
error = real distance - desired distance
a     = 0.2 × error + 0.8 × (front speed - own speed)
a     = a + 0.5 × front acceleration      (only in CACC)
a is limited to between -6 and +2 m/s²
```

- Too far away → speed up. Too close → brake.
- The front truck is slower → brake.
- In CACC we know that the front truck brakes before the speed changes much.

**Alternative:** more advanced controllers (for example model predictive control). We chose this one because we can understand and test it.

### Assumptions

- Straight road, only forward driving and braking.
- The radar is exact. Truck length is not modelled.
- A truck reacts at once (no brake delay).
- All trucks can brake equally well.

### Failures

| Failure | Reaction |
|---|---|
| Messages lost | ACC, bigger distance |
| Radar data lost | SafeStop: maximum braking until standing, tell the other trucks |
| Emergency braking of the leader | Emergency message to all |

### Design findings and open points

- **SafeStop is simple.** The follower brakes with maximum braking (6 m/s²). From 20 m/s that needs about 33 m, which can be more than the gap. Detection also takes 300 ms. A real truck needs its own radar that does not depend on the other truck's program.
- **Old radar values.** In the simulation the "radar" comes over DDS, so it can be up to 100 ms old. At 20 m/s that is up to 2 m. The follower then thinks the gap is a bit bigger than it is. KEEP_LAST(1) does not tell the age of the data. A timestamp or sequence number in `RoadState` should be considered.
- **Time gap jump.** When the mode changes to ACC, the desired distance jumps from small to large, so the follower brakes suddenly. We may change the time gap slowly instead.
- **String stability** (the error must not grow from truck to truck) is not shown yet. Phase 7 will test it with 5 trucks.

## 4. Concurrency model and synchronization (D6, D7, D8)

### Idea: logic first, communication and threads second

The truck logic is one small file (`platoon.h`). It knows nothing about threads or the network. It can be run in three ways:

| | Pthreads | DDS | OpenMP |
|---|---|---|---|
| One truck is | a thread | a program (process) | one loop pass |
| Trucks share | memory (needs a mutex) | nothing, only messages | old/new arrays |
| Needs a lock? | yes, one mutex | no | no |
| Good for | learning threads and locks | the real platoon idea | speed test with many trucks |

### Tasks and periods

| Task | Period (= deadline) |
|---|---|
| Truck: receive, decide, drive, send | 100 ms |
| Monitor prints the platoon (baseline only) | 500 ms |

### Shared data and the race condition (baseline with threads)

Shared: the arrays with trucks, messages and connection state, the smallest gap, and the `running` flag.

**Race condition example:** without a lock, the monitor could print the new position of one truck and the old position of the next one. The distance would be wrong.

**Decision:** one mutex. A thread locks it, does its whole step, unlocks it, and sleeps **without** the lock.

| Mechanism | Good | Bad | Decision |
|---|---|---|---|
| One mutex | simple, monitor sees one moment | trucks cannot calculate at the same time | **Yes** (baseline) |
| One mutex per truck | more parallel | harder, risk of deadlock | No, not needed for 3 trucks |
| Barrier | all trucks do the same step together | one slow truck delays all; real trucks do not wait | Only the built-in one in OpenMP |
| Reduction | fast way to combine values (min, sum) | cannot protect other shared data | Yes (OpenMP) |

### Why shared memory is not the final design

Real trucks have their own computer, memory and clock, and can only exchange messages. So in the final design each truck is a **process** without shared memory. Synchronization then happens through the data:

- A follower **waits** at the start until the first data of the front truck arrives.
- The message number (`seq`) tells which message is newer.
- DDS keeps only the newest value, so a slow follower never works through a queue of old data.

### OpenMP (D8)

- Each truck reads **old** values and writes only **its own new** values, so no mutex is needed.
- `reduction(min:smallest)` finds the smallest distance, `reduction(+:speed_sum)` adds the speeds.
- At the end of the loop all threads wait for each other (built-in barrier). Then the old and new arrays are swapped.
- The trucks here are only a load for a speed test. A real platoon has 2 to 5 trucks, which is too small to gain anything.

### Pthreads or OpenMP?

| | Pthreads | OpenMP |
|---|---|---|
| Best for | different tasks that run all the time | the same work on many items |
| Effort | more code, we control everything | a few `#pragma` lines |
| Our use | one thread per truck | update of many trucks |

## 5. Timing constraints (D9)

| Constraint | Value | Where it comes from | Checked in |
|---|---|---|---|
| Control and message period | 100 ms | R5 | Phase 6 |
| Deadline of one control step | 100 ms (end of the period) | design | Phase 6 |
| Message timeout | 300 ms (3 cycles) | R7 | Phase 7 |
| Distance limit | never below 3 m | R4 | Phase 7 |
| Acceleration limits | -6 to +2 m/s² | R9 | Phase 7 |
| Time to detect lost radar data | 300 ms | D5 | Phase 7 |

Rate Monotonic Scheduling (RMS) is the planned way to check the schedule in Phase 6, after we measure the longest execution time (WCET) of each task.

**Limits to keep in mind:** a sleep is not exact, so a thread period can be a little longer than 100 ms. Thread order can change, so results can differ slightly between runs. The values 300 ms and the control gains are first guesses.

## 6. From design to implementation (input for Phase 5)

| Design element | Planned place in the code |
|---|---|
| Controller, desired gap, motor | `control()`, `desired_gap()`, `move_truck()` in `platoon.h` (kept from the baseline, tag `baseline-sprint1`) |
| Message check (timeout) | one function used by all programs |
| Topics and QoS | an IDL file and the DDS setup of each truck |
| One program per truck | one source file, started once per truck |
| SafeStop | in the follower loop |

A first prototype of this design exists in the git history (commit `a1b2e25`). It is **not** part of the Phase 1 to 4 result.
