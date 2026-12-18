# Truck Platooning (DPS + ESE)

Semester project, FH Dortmund.

A **leader truck** is driven by a person. The **follower trucks** drive behind it automatically and keep a safe distance. Each follower uses its **radar** and **wireless messages** from the truck in front. If the messages stop, it uses only the radar and keeps a bigger distance. If the radar data stops, it brakes to a stop.

The trucks exchange their messages with **DDS** (decision D1 in Phase 4; reasons at the [end of this page](#why-dds-and-not-mqtt)). Our prototype is a software simulation in C.

![DDS architecture](docs/diagrams/dds_architecture.svg)

## Project lifecycle

We work in 9 phases. **Phases 1 to 4 (design) are done and in review. Phases 5 to 9 are still open.**

| Phase | Content | Status | Where |
|---|---|---|---|
| 1 | Problem definition | Done, in review | [docs/01-problem-definition.md](docs/01-problem-definition.md) |
| 2 | Requirements and system analysis (ESE) | Done, in review | [docs/02-requirements.md](docs/02-requirements.md) |
| 3 | System architecture and behaviour modelling (ESE + DPS) | Done, in review | [docs/03-architecture-behaviour.md](docs/03-architecture-behaviour.md) |
| 4 | Technical design and decisions (DPS + ESE) | Done, in review | [docs/04-technical-design.md](docs/04-technical-design.md) |
| 5 | Implementation (DPS): improve the baseline, integrate DDS | **Open** (baseline: tag `baseline-sprint1`, first DDS prototype: commit `a1b2e25` in the history) | [docs/05-implementation.md](docs/05-implementation.md) |
| 6 | Scheduling and performance analysis | Open | [docs/06-timing-performance.md](docs/06-timing-performance.md) |
| 7 | Verification, validation and safety (ESE) | Open | [docs/07-verification-safety.md](docs/07-verification-safety.md) |
| 8 | Integration and final evaluation, comparison with the baseline | Open | [docs/08-evaluation.md](docs/08-evaluation.md) |
| 9 | Documentation and presentation (IEEE paper, repository, slides, contribution record) | Open | [docs/09-documentation/](docs/09-documentation/README.md) |

**Live progress:** every phase is a [Milestone](https://github.com/MayK-19/Team05-truck-platooning/milestones) with a progress bar. Every task is an issue on the [Project board](https://github.com/MayK-19/Team05-truck-platooning/projects). See [Where to see the progress](#where-to-see-the-progress) below.

## Files

| File | Content |
|---|---|
| [docs/01-problem-definition.md](docs/01-problem-definition.md) | Problem, why it is needed, objectives, scope |
| [docs/02-requirements.md](docs/02-requirements.md) | Boundary, actors, use cases, scenarios, requirements R1 to R14 |
| [docs/03-architecture-behaviour.md](docs/03-architecture-behaviour.md) | Block, activity, sequence and state diagrams |
| [docs/04-technical-design.md](docs/04-technical-design.md) | Decisions: communication (DDS), control, concurrency, synchronization, timing |
| [docs/05-implementation.md](docs/05-implementation.md) to [docs/09-documentation/](docs/09-documentation/README.md) | Phases 5 to 9 (filled as the work is done) |
| [docs/agile/](docs/agile/) | Working agreement, sprint plan, sprint reviews, board setup |
| [CONTRIBUTING.md](CONTRIBUTING.md) | **How to work: branches, commits, pull requests, review** |
| [docs/diagrams/](docs/diagrams/) | All diagrams as editable draw.io files (+ SVG pictures) |
| [docs/Truck_Platooning_Communication_Recommendation_EN.pdf](docs/Truck_Platooning_Communication_Recommendation_EN.pdf) | Written recommendation for the communication choice |
| tag `baseline-sprint1` | **Baseline code** (Sprint 1: Pthreads and OpenMP). Not in the `test` branch, because Phase 5 has not started. |
| commit `a1b2e25` | First DDS prototype (Phase 5 preview), only in the git history |

## Code

There is no code on this branch. The code belongs to Phase 5 and later.

- **Baseline (Sprint 1):** the Pthreads simulation and the OpenMP speed test. In Phase 5 we improve it, and in Phase 8 we compare the result with it. Get it with `git checkout baseline-sprint1`.
- **DDS prototype:** one program per truck over DDS, in the git history at commit `a1b2e25`. Look at it with `git show a1b2e25:src/platoon_dds.c`.

## Team

| Member | Area |
|---|---|
| Devashish Despande | Communication |
| Deepa Halapeti | Distance control |
| Prasad Hule | Pthreads, synchronization, timing |
| Mayuresh Kumbhar | OpenMP, performance, testing |
| Daniel Rfaiee | Requirements, models, safety (ESE) |

## How we work (agile)

We work in 2-week **sprints**. Every task is a **GitHub issue** with an owner, a reviewer, a phase and a "done when" list. Every task is finished by a **pull request** from a short branch (`<name>/<issue>-<short-title>`) into `main`, reviewed by another team member and merged with a merge commit, so every commit stays visible under its author.

Full rules: [CONTRIBUTING.md](CONTRIBUTING.md) and [docs/agile/working-agreement.md](docs/agile/working-agreement.md).

## Where to see the progress

| Question | Where |
|---|---|
| How much of each phase is done? | **Issues → Milestones** (Phase 1 to Phase 9, with progress bars) |
| What is pending, who owns it, what is next? | **Projects** → backlog table (grouped by phase), sprint board, roadmap |
| What did each member do? | **Insights → Contributors** (commits on `main`), pull requests by author, `docs/09-documentation/contribution-record.md` |
| Who reviewed what? | **Pull requests** → closed, filter "reviewed-by" |
| Do the checks pass? | **Actions** tab (build, tests, docs links) |
| What is the plan? | [docs/agile/sprint-plan.md](docs/agile/sprint-plan.md) |
| What happened in a sprint? | [docs/agile/sprint-1.md](docs/agile/sprint-1.md), `sprint-2.md`, ... |

## Backlog

The backlog lives on the **Project board**, not in this file, so there is one single source of truth. It has 53 tasks over the 9 phases. The plan and the workload per member are in [docs/agile/sprint-plan.md](docs/agile/sprint-plan.md).

| Sprint | Goal |
|---|---|
| 1 | Phases 1 to 4 (done) |
| 2 | Phase 5 core: DDS integration, message check, SafeStop, baseline improvements, build and CI |
| 3 | Phase 5 rest (QoS, join, leave, emergency) and Phase 6 (timing and performance) |
| 4 | Phase 7: tests, safety analysis, stability |
| 5 | Phase 8: full run and evaluation against the baseline |
| 6 | Phase 9: paper, slides, repository cleanup, contribution record |

## Risks and open points

| Risk / open point | What we will do |
|---|---|
| We cannot prove stability mathematically yet | Show it by simulation first (Phase 7) |
| Everything runs on one PC, so real wireless delay is not tested | DDS runs one process per truck. Later: test over a real network |
| DDS discovery needs multicast, which may not work in WSL or Wi-Fi | Set a fixed peer list in the DDS configuration if needed |
| DDS is harder to learn than MQTT | Keep the DDS code small; only a few lines are DDS |
| Values (300 ms, control gains) are first guesses | Check them in Phases 6 and 7 |
| The ESE-only member needs input from the others | Short meeting before each work step |

**Questions for the lecturers:** see [Phase 1](docs/01-problem-definition.md#open-questions-for-the-lecturers).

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
