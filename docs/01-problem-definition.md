# Phase 1 – Problem definition

## The problem

Heavy trucks drive on motorways one behind the other. Each driver must keep a large distance to the truck in front, because a human needs about one to two seconds to react to braking. Long gaps use a lot of road space.

If the following trucks could drive **automatically** and react **faster than a human**, they could drive closer together in a **platoon**. But a short distance is only safe if the follower always knows what the truck in front does, and always has a safe reaction when something fails (radar, wireless link, a truck program).

> **Problem statement:** How can a follower truck keep a short, speed-dependent distance to the truck in front, and still stay safe when the wireless messages or sensors fail?

## Why is the project needed?

| Reason | Explanation |
|---|---|
| Shorter distance | A computer reacts faster than a driver, so a smaller gap can still be safe. |
| Fuel and road use | Closer trucks can save fuel and use less road space. *(Sources with numbers still to add; we do not claim figures here.)* |
| Safety is the hard part | A short gap is dangerous when something fails. The system must **detect** failures and **fall back** to a safe behaviour. |
| Learning goal | The project combines two courses: **DPS** (distributed and parallel systems: communication, concurrency, timing) and **ESE** (embedded systems engineering: requirements, models, safety, verification). |

## Idea of the solution

- A **leader truck** is driven by a person.
- **Follower trucks** drive behind it automatically.
- Each follower uses its **radar** (distance and speed of the truck in front) and **wireless messages** from that truck (for example its acceleration).
- **Normal mode (CACC):** radar and messages, small time gap.
- **Fallback (ACC):** if the messages stop, the follower uses only the radar and keeps a bigger gap.
- **Last resort (SafeStop):** if the radar data is lost, the follower brakes to a stop.

## Objectives

| # | Objective | Phase |
|---|---|---|
| O1 | Define what the system must do and where its boundary is | 2 |
| O2 | Model the system: structure, behaviour, communication | 3 |
| O3 | Decide the communication approach, the control behaviour, the concurrency model, the synchronization and the timing constraints | 4 |
| O4 | Improve the existing code and integrate the chosen communication approach | 5 |
| O5 | Analyse timing and performance | 6 |
| O6 | Verify and validate the system and analyse its safety | 7 |
| O7 | Run the complete system and compare it with the baseline | 8 |
| O8 | Write the IEEE paper, the repository, the presentation and the contribution record | 9 |

## Scope

| In scope | Not in scope |
|---|---|
| Driving forward and braking on a straight road | Steering and lane keeping |
| 2 to 5 trucks, speed up to 25 m/s (90 km/h) | Security and attacks on the wireless link |
| Software simulation in C | Real hardware and a real vehicle radio |
| Loss of messages, radar failure, emergency braking | Replacing a failed leader |
| Join and leave of a truck (later extension) | Traffic, other road users, junctions |

## Expected outcomes

1. A requirements and analysis document (Phase 2).
2. SysML-style models: blocks, activity, sequence and state diagrams (Phase 3).
3. A documented design with a reason for every important decision (Phase 4).
4. An improved implementation compared with the Sprint 1 baseline (Phases 5 to 8).
5. Evidence from tests, timing analysis and safety analysis (Phases 6 and 7).
6. The paper, the repository and the presentation (Phase 9).

## Success criteria (first proposal)

- The distance to the truck in front never goes below **3 m** in the test scenarios.
- If messages stop, the follower **detects it within 300 ms** and switches to radar only.
- If the radar data stops, the follower **brakes to a stop**.
- The design is explained so that a new team member can understand it.

## Open questions for the lecturers

1. Is a documented or virtual hardware mapping (for example Tinkercad) enough?
2. Is simulation enough to show stability?
3. Is DDS between programs on one PC (no real wireless link) acceptable?
