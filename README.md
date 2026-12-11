# Truck Platooning (DPS + ESE)

Semester project, FH Dortmund.

A **leader truck** is driven by a person. The **follower trucks** drive behind it automatically and keep a safe distance. Each follower uses its **radar** and **wireless messages** from the truck in front. If the messages stop, it uses only the radar and keeps a bigger distance.

Our prototype is a software simulation in C. The trucks talk to each other with **DDS** (see [why DDS and not MQTT](#why-dds-and-not-mqtt)).

![DDS architecture](docs/diagrams/dds_architecture.svg)

## Files

| File | Content |
|---|---|
| [docs/requirements.md](docs/requirements.md) | What the system must do, with status |
| [docs/communication.md](docs/communication.md) | Messages, state machine, sequence diagrams, time |
| [docs/control.md](docs/control.md) | How a truck keeps the distance |
| [docs/models.md](docs/models.md) | Use cases, blocks, activity diagrams (ESE) |
| [docs/concurrency.md](docs/concurrency.md) | Threads, mutex, OpenMP, performance, timing |
| [docs/diagrams/](docs/diagrams/) | All diagrams as editable draw.io files (+ SVG pictures) |
| [src/platoon.h](src/platoon.h) | Truck logic (no threads, no network) |
| [src/platoon_msgs.idl](src/platoon_msgs.idl) | The two DDS topics (message definitions) |
| [src/platoon_dds.c](src/platoon_dds.c) | **1 program per truck, talking over DDS** |
| [src/platoon_threads.c](src/platoon_threads.c) | 3 trucks with Pthreads in one program |
| [src/platoon_openmp.c](src/platoon_openmp.c) | Speed test with OpenMP |
| [src/Makefile](src/Makefile), [src/run_dds.sh](src/run_dds.sh) | Build and start everything |

**Where do I start reading the code?** First `platoon.h` (about 100 lines, the whole truck logic), then `platoon_threads.c` (the simplest way to run it), then `platoon_dds.c`.

## How to run (Linux or WSL)

One-time setup (Ubuntu / WSL):

```bash
sudo apt install build-essential cyclonedds-dev
```

Build and run:

```bash
cd src
make                      # builds all three programs

./run_dds.sh              # 3 trucks as 3 programs, talking over DDS
./platoon_threads         # 3 trucks as 3 threads in one program
./platoon_openmp          # speed test with OpenMP
```

You can also start the DDS trucks by hand, each in its own terminal: `./platoon_dds 2`, `./platoon_dds 1`, `./platoon_dds 0`. Try stopping truck 1 with Ctrl+C while they drive: the truck behind switches to ACC, then to `STOP` and brakes to a standstill (the printed gap is no longer meaningful, because truck 1 does not exist any more).

What you should see: the trucks drive in CACC (messages + radar), at 4 s the link breaks and the followers switch to ACC (radar only), at 7 s the messages are back and they switch back. The smallest gap stays far above 3 m.

## Why DDS and not MQTT?

Both are "publish and subscribe": a sender writes to a topic, receivers subscribe to the topic. The big difference is **who is in the middle**.

![MQTT versus DDS](docs/diagrams/mqtt_vs_dds.svg)

### Advantages and disadvantages

| | Advantages | Disadvantages |
|---|---|---|
| **MQTT** | Very simple, small, quick to learn<br>Runs on very small devices<br>Huge number of tutorials, tools and brokers<br>Works over the internet and through firewalls easily | **Needs a broker.** If the broker or the link to it fails, nobody gets any message (single point of failure)<br>All messages take a detour: sender → broker → receiver<br>Runs over TCP: a lost packet is re-sent and blocks the newer data behind it<br>No way to say "this data must arrive within 300 ms"<br>Message content is not described (just bytes or text)<br>A dead sender is noticed only after a keep-alive timer (often seconds) |
| **DDS** | **No broker**, the trucks talk directly<br>Automatic discovery, no addresses to configure<br>Many QoS settings: deadline, liveliness, history, reliability, latency budget<br>Runs over UDP: lost data can be skipped, newest data is not blocked<br>Typed messages from an IDL file, so sender and receiver cannot disagree about the format<br>Standard in robotics (ROS 2) and used in vehicles<br>Has a security standard (DDS Security) | Harder to learn, more settings<br>Bigger library than an MQTT client<br>Fewer beginner tutorials<br>Automatic discovery often uses multicast, which can be blocked in some networks (for example Wi-Fi or WSL)<br>Needs a build step for the IDL file |

### Comparison for our platoon

| Question | MQTT | DDS | Why it matters for platooning |
|---|---|---|---|
| Central server? | Yes, the broker | No | A truck platoon on a road cannot depend on one server that can fail |
| Path of a message | sender → broker → receiver | sender → receiver | Less delay, and less that can break |
| Transport | TCP | UDP (RTPS) | We want the newest data, not old data that is re-sent |
| Detect missing data | only by own timer | built in: **Deadline** and **Liveliness** QoS | This is our 300 ms rule (R7) |
| Old data | Retained message or queue may deliver old values | **History keep-last 1**: only the newest value | An old brake command is dangerous |
| Lost message | QoS 1 or 2 re-sends it (more delay) | best effort: skip it, the next comes in 100 ms | In control, late data is worse than missing data |
| Message format | free text or bytes | typed (IDL) | Fewer mistakes between sender and receiver |
| Many receivers | each through the broker | one write, DDS delivers to all | Leader data goes to all followers |
| Security | TLS and passwords on the broker | DDS Security (authentication, encryption, access control) | Out of scope for now |
| Effort | low | medium | The price of DDS: more to learn |

### What this means for safety

- **No single point of failure.** If one truck fails, the other trucks still talk to each other.
- **Failure is detected, not guessed.** DDS has settings to say "I expect new data every 100 ms" (Deadline) and "tell me if the sender is gone" (Liveliness). That is the safety rule R7 as a setting. Today we count the missed cycles ourselves in `link_update()`. Using the DDS deadline instead is a planned improvement.
- **Newest data wins.** Keep-last-1 and best-effort mean a follower never acts on a queue of old messages.
- **The fallback does not depend on the network.** In any case the follower switches to radar-only (ACC) when messages stop. DDS makes the detection simple, but the safe behaviour is our own control logic.

### What we do NOT claim

- Neither DDS nor MQTT is a safety-certified protocol by itself. The safety comes from our design (timeout, fallback, bigger distance).
- We did not measure the delay of MQTT in this project. The advantages above come from how the two protocols work, not from our own measurement. Our simulation runs on one PC, so it does not show real wireless delay.
- Real V2V platooning on the road uses special vehicle radio standards (for example ITS-G5 or C-V2X). DDS here is the software layer in our prototype.
- MQTT would still be the better choice for sending slow data (for example truck status) to a cloud server. It does not have to be either-or in a full system.

## Status (Sprint 1)

| Done (first version) | Ongoing | Planned |
|---|---|---|
| 14 requirements | Review of requirements and diagrams | Join, leave, emergency messages |
| Communication (DDS) and control design | Testing the 300 ms timeout | Test cases |
| Use case, block, activity, sequence and state diagrams (draw.io) | | Stability check with 5 trucks |
| Pthreads simulation with 3 trucks | | Timing analysis (WCET, RMS) |
| DDS version: 1 program per truck, safe stop if radar data stops | | DDS Deadline and Liveliness QoS |
| OpenMP speed test | | Fault tree, parametric and internal block diagrams |

## Team

| Member | Area |
|---|---|
| Devashish Despande | Communication |
| Deepa Halapeti | Distance control |
| Prasad Hule | Pthreads, synchronization, timing |
| Mayuresh Kumbhar | OpenMP, performance, testing |
| Daniel Rfaiee | Requirements, models, safety (ESE) |

## How we work on GitHub

1. Every task is an **issue** with a goal, a "done when" list, an owner and a reviewer.
2. The board has the columns **To do, In progress, Review, Done**.
3. We work on a **branch** (for example `issue-7-timeout`) and open a **pull request** that says `Closes #7`.
4. The reviewer checks it and merges it. Nobody merges their own work.
5. A task is **done** when the "done when" list is met, it is reviewed, and the status here and in the requirements is updated.

## Backlog

Order of work: requirements → design and models → code → tests.

| Issue | Task | Done when | Req. | Owner / Reviewer | Priority | Needs | Status |
|---|---|---|---|---|---|---|---|
| #1 | Write requirements | Each has an ID and a check method | all | Daniel Rfaiee / Devashish Despande | High | - | Review |
| #2 | Use case, block, activity diagrams | Diagrams show on GitHub | R1, R2 | Daniel Rfaiee / Devashish Despande | High | #1 | Review |
| #3 | Communication design (DDS topics, QoS) | Data, state machine, sequence diagram | R5-R7 | Devashish Despande / Deepa Halapeti | High | #1 | Review |
| #4 | Distance control design | Formula and assumptions written | R3, R4, R9 | Deepa Halapeti / Prasad Hule | High | #1 | Review |
| #5 | Pthreads simulation | Runs with 3 trucks and stops cleanly | R10 | Prasad Hule / Mayuresh Kumbhar | High | #3, #4 | Review |
| #6 | OpenMP speed test | Same result with 1, 2, 4, 8 threads | R11 | Mayuresh Kumbhar / Daniel Rfaiee | Medium | #4 | Review |
| #7 | Detect lost messages | Follower switches to radar after 300 ms, tested | R7 | Devashish Despande / Deepa Halapeti | High | #3, #5 | In progress |
| #8 | Test cases | One test each for R3-R7 | R3-R7 | Mayuresh Kumbhar / Daniel Rfaiee | High | #5 | To do |
| #9 | Timing analysis | Execution times measured, RMS check | - | Prasad Hule / Mayuresh Kumbhar | Medium | #5 | To do |
| #10 | Fault tree and parametric diagram | 2 fault trees, 1 parametric diagram | R4, R12 | Daniel Rfaiee / Devashish Despande | Medium | #2 | To do |
| #11 | Stability check | 5 trucks, distance error does not grow | R13 | Deepa Halapeti / Prasad Hule | High | #5 | To do |
| #12 | Join, leave, emergency | Works in the simulation | R8, R14 | Devashish Despande / Deepa Halapeti | Medium | #7 | To do |
| #13 | Move communication to DDS | 3 trucks run as 3 programs, same result as Pthreads | R15 | Devashish Despande / Prasad Hule | High | #3, #5 | Review |
| #14 | Use DDS Deadline and Liveliness QoS | Timeout of 300 ms comes from DDS, tested | R7 | Devashish Despande / Deepa Halapeti | Medium | #13 | To do |

## Next sprint

1. Test the lost-message detection (#7) and write test cases (#8).
2. Run 5 trucks with hard braking and check stability (#11).
3. Measure task execution times (#9).
4. First fault tree (#10).
5. Use the DDS Deadline QoS for the 300 ms timeout (#14).

## Risks and open points

| Risk / open point | What we will do |
|---|---|
| We cannot prove stability mathematically yet | Show it by simulation first |
| Everything runs on one PC, so real wireless delay is not tested | DDS already runs one process per truck. Next: test over a real network |
| DDS discovery needs multicast, which may not work in WSL or Wi-Fi | Set a fixed peer list in the DDS configuration if needed |
| DDS is harder to learn than MQTT | `platoon_dds.c` is kept small; only the lines with `dds_` are DDS |
| Values (300 ms, control gains) are first guesses | Test them in the simulation |
| The ESE-only member needs input from the others | Short meeting before each work step |

**Questions for the lecturers**
1. Is a documented or virtual (Tinkercad) hardware mapping enough?
2. Is simulation enough to show stability?
3. Is DDS between programs on one PC (no real wireless link) acceptable?
