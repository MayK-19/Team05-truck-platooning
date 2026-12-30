# Truck Platooning (DPS + ESE) .

Semester project, FH Dortmund. A **leader truck** is driven by a person. **Follower trucks** drive behind it automatically and keep a safe distance, using their radar and wireless messages (DDS) from the truck in front.

Every phase and every task is a GitHub issue with an owner and a reviewer. Daily work goes to the branch `test` through pull requests. When a phase is ready, it moves from `test` to `main`.

## Project lifecycle

| Phase | Content | Status |
|---|---|---|
| 1 | [Problem definition](docs/01-problem-definition.md) | First version, in review |
| 2 | [Requirements and system analysis (ESE)](docs/02-requirements.md) | First version, in review |
| 3 | [System architecture and behaviour modelling (ESE + DPS)](docs/03-architecture-behaviour.md) | First version, in review |
| 4 | [Technical design and decisions (DPS + ESE)](docs/04-technical-design.md) | First version, in review |
| 5 | Implementation (DPS): improve the baseline, integrate DDS | Not started |
| 6 | Scheduling and performance analysis (ESE + DPS) | Not started |
| 7 | Verification, validation and safety (ESE) | Not started |
| 8 | Integration and final evaluation | Not started |
| 9 | Documentation and presentation | Not started |

The status above changes when the **Milestone** of a phase is complete. The live numbers are on GitHub:

| Question | Where |
|---|---|
| How much of each phase is done? | **Issues → Milestones** (Phase 1 to Phase 9, progress bars) |
| What is pending, who owns it, what is next? | **Projects** (backlog table, sprint board, roadmap) |
| What did each member do? | **Insights → Contributors**, pull requests by author |
| Who reviewed what? | **Pull requests** → closed |
| Do the checks pass? | **Actions** |

## Team

| Member | Area |
|---|---|
| Devashish Despande | Communication |
| Deepa Halapeti | Distance control |
| Prasad Hule | Pthreads, synchronization, timing |
| Mayuresh Kumbhar | OpenMP, performance, testing |
| Daniel Rfaiee | Requirements, models, safety (ESE) |

## How we work

2-week sprints. One issue per task, one short branch per issue (`<name>/<issue>-<short-title>`), one pull request per issue, reviewed by another member and merged with a merge commit. Rules: [CONTRIBUTING.md](CONTRIBUTING.md) and [docs/agile/working-agreement.md](docs/agile/working-agreement.md). Plan and workload: [docs/agile/sprint-plan.md](docs/agile/sprint-plan.md).

## Where the earlier code is

- **Sprint 1 baseline** (Pthreads and OpenMP): tag `baseline-sprint1`.
- **First DDS prototype** (one program per truck): commit `a1b2e25` in the history.

Both are the starting point for Phase 5.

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
- **Failure is detected, not guessed.** DDS has settings to say "I expect new data every 100 ms" (Deadline) and "tell me if the sender is gone" (Liveliness). That is the safety rule R7 as a setting. In the Sprint 1 baseline we count the missed cycles ourselves. Using the DDS deadline instead is planned for Phase 5.
- **Newest data wins.** Keep-last-1 and best-effort mean a follower never acts on a queue of old messages.
- **The fallback does not depend on the network.** In any case the follower switches to radar-only (ACC) when messages stop. DDS makes the detection simple, but the safe behaviour is our own control logic.

### What we do NOT claim

- Neither DDS nor MQTT is a safety-certified protocol by itself. The safety comes from our design (timeout, fallback, bigger distance).
- We did not measure the delay of MQTT in this project. The advantages above come from how the two protocols work, not from our own measurement. Our simulation runs on one PC, so it does not show real wireless delay.
- Real V2V platooning on the road uses special vehicle radio standards (for example ITS-G5 or C-V2X). DDS here is the software layer in our prototype.
- MQTT would still be the better choice for sending slow data (for example truck status) to a cloud server. It does not have to be either-or in a full system.
