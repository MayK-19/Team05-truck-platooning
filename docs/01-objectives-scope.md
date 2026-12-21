# Phase 1 – Objectives, scope and success criteria

Issue [#5](https://github.com/MayK-19/Team05-truck-platooning/issues/5) · Owner: Mayuresh Kumbhar · Reviewer: Daniel Rfaiee

**Status: proposal for team review.** The problem statement, the motivation and the idea of the solution belong to issue [#4](https://github.com/MayK-19/Team05-truck-platooning/issues/4) (Prasad) and are not repeated here. This page replaces the sections "Objectives", "Scope" and "Success criteria" of the [draft on `test`](https://github.com/MayK-19/Team05-truck-platooning/blob/fc623d1/docs/01-problem-definition.md).

R1 to R14 are the [requirements proposed in PR #59](https://github.com/MayK-19/Team05-truck-platooning/pull/59) and S1 to S9 are the [scenarios proposed in PR #60](https://github.com/MayK-19/Team05-truck-platooning/pull/60). Both are still under review. If an ID or a value changes there, this page must change too. The course sources [A] to [E] are listed at the end.

## Objectives

**Main objective:** develop and evaluate a simulated platoon of two to five trucks in which each follower keeps a speed-dependent gap to the truck in front, and reaches a defined safe behaviour when wireless messages or radar data fail.

Each phase has one objective. A phase is complete when its result can be shown on `main`.

| Phase | Objective | Complete when | Issues | Course task |
|---|---|---|---|---|
| 1 Problem definition | Agree on the problem, the scope and how we measure success | Both Phase 1 pages are reviewed and merged | #4, #5 | [D] paper introduction |
| 2 Requirements and analysis | State what a follower must do and where its boundary is | At least 10 requirements have a check; context, use cases and scenarios are agreed | #6, #7 | ESE Task 1 [C] |
| 3 Architecture and behaviour | Model structure, interaction and behaviour consistently | Block, activity, sequence and state diagrams use the same signals, messages and state names | #8, #9, #10 | ESE Tasks 1 and 2 [C], DPS Tasks 1 and 2 [A] |
| 4 Technical design | Decide on communication, control, concurrency and timing, with reasons | Every decision names the alternative and the requirement it serves | #11 to #14 | DPS Task 4 [B] |
| 5 Implementation | Turn the design into a distributed program, with parallel code inside a node where it helps | One process per truck runs the modelled behaviour; Pthreads and OpenMP versions build from `main` | #15 to #24 | DPS Tasks 3 [A] and 5 [B] |
| 6 Timing and performance | Show that the tasks meet their deadlines and measure the parallel speed-up | Worst-case execution times, an RMS or EDF check and the OpenMP measurements are recorded | #25 to #29 | ESE Task 3 [C], DPS Task 5 [B] |
| 7 Verification and safety | Check the behaviour against the requirements, including failures | Inspections, tests and fault trees are recorded and traced to requirements | #30 to #39 | ESE Tasks 4 and 5 [C] |
| 8 Integration and evaluation | Run the complete platoon and compare it with the Sprint 1 baseline | S1 to S9 have logs, and every requirement has a result | #40 to #44 | DPS Task 5, simulation [B] |
| 9 Documentation | Explain the system and each member's contribution | Paper, presentation, affidavit and contribution records are delivered | #45 to #56 | [B], [D] |

The parametric and internal block diagrams of ESE Task 2 are planned in Phase 7 (#38), although Phases 4 and 5 already need them.

## Scope

### In scope

| Area | What we cover | Related |
|---|---|---|
| Driving | Forward driving and braking on a straight road, up to 25 m/s (90 km/h) | R1, R3, R9 |
| Platoon | Two to five trucks including the leader; the reference case has four | R2 |
| Leader | Driver input to the leader; in test runs it can come from a script | R1 |
| Normal following | CACC: radar plus the acceleration sent by the truck in front | R3 to R6 |
| Failure handling | Lost, repeated, old or wrong-sender messages; radar loss; return to normal mode | R6, R7, R12 |
| Platoon events | Join and leave with the leader's agreement; emergency braking of the leader | R8, R14 |
| Distributed execution | One process per truck, which exchanges data only through messages | R5, R6 |
| Parallel execution | Pthreads and OpenMP implementations, race checks and measurements | R10, R11 |
| Environment | A software simulation of vehicle motion, radar and message loss | S1 to S9 |
| Engineering evidence | SysML/UML models, scheduling analysis, tests, inspections and fault trees | ESE Tasks 1 to 5 [C] |

### Out of scope

| Not covered | Reason |
|---|---|
| Steering, lane keeping and lane changes | The project studies the gap between trucks, which is longitudinal control |
| Real trucks, real radar and a real vehicle radio | Not available; we use simulated inputs |
| Security of the wireless link | A separate topic; we only handle communication faults, not attacks |
| Measured fuel savings | The simulation has no fuel model, so we make no claim of our own |
| Junctions, slopes and other road users | Not needed for S1 to S9. Obstacle detection is listed below because the course names it |

### Pending decisions

These topics appear in the course material but the team has not agreed how to treat them. They are **neither in scope nor excluded** until the team decides or a lecturer answers. The recommendations are input for that discussion.

| Topic | What the course says | Current state | Recommendation |
|---|---|---|---|
| Logical matrix clock | Clock synchronization "should be implemented by the logical matrix clock pattern" [B] | No issue. The [design draft](https://github.com/MayK-19/Team05-truck-platooning/blob/fc623d1/docs/04-technical-design.md) uses only message numbers | Use it to order events such as join, leave and emergency braking. Keep the 300 ms timeout on a local physical clock: logical clocks cannot measure deadlines, and they are difficult when processes come and leave [E] |
| GPU | "Use GPUs for the implementation of parts of the algorithm" [B] | No issue. The draft plans OpenMP only | Use it for the many-truck speed test, where the same loop runs for every truck. Two to five trucks are too few to gain from it |
| Leader election | Named as an example for the simulation [B] | No issue. The draft excluded the replacement of a failed leader | Ask whether it is expected. If yes, start with a simulation of leader failure and election among the remaining trucks |
| Obstacle detection | Named as an example for the simulation [B] | No issue | If needed, add an obstacle in front of the leader as one more braking scenario |
| Prototype hardware | Map part of one block to prototype hardware, for example Arduino, Raspberry Pi or Tinkercad [C, Task 2] | No issue; form is unclear | Ask whether a Tinkercad model or a documented mapping is enough |
| Evidence by simulation | An own simulation environment is allowed [B] | DDS between processes on one PC | Ask whether this setup is accepted, and whether simulation is enough to show stability |

A decision for a topic needs an owner, an issue and an update of this page. The topic then moves to one of the two tables above.

## Success criteria

A criterion is **met** only when a recorded run or document on `main` shows it, together with the commit, the configuration and the output. A green CI run alone is not evidence, because CI also passes while the repository has no code or tests.

**Open** in the last column marks a value that the team still has to agree. It must be fixed before the test is run, so that the limit is not chosen to fit the result.

### The system works

| ID | Criterion | Req. | Evidence | Value still open |
|---|---|---|---|---|
| SC1 | Platoons of 2, 3, 4 and 5 trucks complete S1. Each follower follows the truck directly in front without driver input. | R1, R2 | #40 | – |
| SC2 | In steady driving, each follower holds the target gap of 5 m + time gap × own speed within the tolerance. | R3 | #30, #44 | **Open:** tolerance, settling time, final time gaps (test start: 0.8 s CACC, 1.6 s ACC) |
| SC3 | The gap between every pair of neighbouring trucks is at least 3 m at every simulation step of S1 to S9. | R4 | #30, #40 | **Open:** start speeds and gaps per scenario |
| SC4 | With radar available, a follower changes to ACC once 300 ms have passed without a new valid message, and returns to CACC with the next valid one. | R7 | #30, #32 | **Open:** allowed delay after 300 ms. Proposal: one control cycle (100 ms) |
| SC5 | Repeated, older and wrong-sender messages change neither the control input nor the timeout. | R6 | #30, #32 | – |
| SC6 | After radar loss is detected, the follower enters SafeStop and brakes to standstill, with and without wireless messages. | R12 | #32 | **Open:** maximum detection time |
| SC7 | With five trucks in S9, the largest gap error does not grow from one follower to the next. | R13 | #35 | – |
| SC8 | Membership changes only after the leader accepts, and every follower receives the leader's emergency message. | R8, R14 | #22, #23, #40 | **Open:** maximum delivery time for the emergency message |

### The implementation is sound

| ID | Criterion | Req. | Evidence | Value still open |
|---|---|---|---|---|
| SC9 | Every control step finishes within its 100 ms period, and an RMS or EDF analysis with measured or calculated worst-case times shows that the task set is schedulable. | R5 | #25, #28 | – |
| SC10 | ThreadSanitizer reports no data race in the threaded version on the tested runs. | R10 | #34 | – |
| SC11 | OpenMP runs with 1, 2, 4 and 8 threads give equivalent truck states. Their run times are reported and explained with Amdahl's law, even if the speed-up is small. | R11 | #19, #26 | **Open:** numerical tolerance |

### The engineering work is complete

| ID | Criterion | Source | Evidence |
|---|---|---|---|
| SC12 | At least 5 unit tests, 5 defect tests and 3 component or interface tests are defined and executed, and one component is developed test-first. | ESE Task 4 [C] | #30 to #33 |
| SC13 | Every member has inspected one document, model or source file of another member, and the findings are recorded. | ESE Task 4 [C] | #39 |
| SC14 | At least 2 hazards have a fault tree with at least 3 events each, with probabilities and countermeasures. | ESE Task 5 [C] | #36, #37 |
| SC15 | Each of R1 to R14 is traced to a design element, a test and a result. Requirements that are not met are reported as not met. | ESE Task 4 [C] | #24, #42 |
| SC16 | The same scenarios are run on the baseline `baseline-sprint1` and on the final version, where the baseline supports them, and the differences are explained. | Team goal | #41 |
| SC17 | The paper and the signed affidavit are in the `final` folder and the paper is on ILIAS by 31 January 2027. The presentation is delivered, with a part from every member. | [B], [D] | #45 to #56 |

## Course sources

- **[A]** DPS semester project slides, 20.10.26, slide 3 (Tasks 1 to 3).
- **[B]** DPS semester project slides, 15.12.26, slide 3 (Tasks 4 and 5, simulation) and slides 4 to 6 (documentation, affidavit).
- **[C]** ESE homework/semester project slides, 10.11.26, slides 2 to 6 (Tasks 1 to 5).
- **[D]** ESE homework organisation slides, 15.12.26, slides 2 and 3 (presentation, paper, deadline).
- **[E]** DPS lecture "Times and Clocks", slide 31 (summary on logical clocks).
