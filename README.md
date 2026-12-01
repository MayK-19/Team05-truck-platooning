# Truck Platooning (DPS + ESE Semester Project)

Joint project for Distributed and Parallel Systems (DPS) and Embedded Software Engineering (ESE), FH Dortmund.

## Overview
A leader truck (driver-controlled) coordinates driverless follower trucks via V2V communication. Each follower keeps a safe gap to its predecessor using radar and exchanged data, and degrades safely if communication fails. The prototype is a software simulation.

## Objectives
- Data, signals, protocol and state machines for V2V communication (DPS Task 1)
- Control behaviour, robustness and stability (DPS Task 2)
- Functional simulation refined with Pthreads and OpenMP (DPS Task 3)
- SysML analysis and design models (ESE Tasks 1 and 2)
- Scheduling, verification and hazard analysis (ESE Tasks 3 to 5)

## Team and work areas
| Member | GitHub | Work area |
|---|---|---|
| M1 | @TODO | V2V Communication and Protocol |
| M2 | @TODO | Platoon Control and Stability |
| M3 | @TODO | Real-Time Execution and Synchronization |
| M4 | @TODO | Parallel Performance and Verification |
| M5 | @TODO | Requirements, Architecture and Safety (ESE only) |

## Workflow
Requirements -> Modeling -> Functional implementation -> Concurrent implementation -> Verification.
Work items are GitHub Issues with owner, reviewer and acceptance criteria. Every change goes through a branch and a reviewed pull request. Nobody merges their own PR.

## Status (Sprint 1)
| Area | Status | File |
|---|---|---|
| Requirements (15 Must, 5 Planned) | draft | docs/ese/requirements_v0.1.md |
| Data, signals, protocol, state machine | initial concept | docs/dps/protocol_spec.md |
| Control behaviour, mode state machine | initial concept | docs/dps/control_concept.md |
| SysML analysis model: requirements overview, use cases, context, blocks, sequence, state machines, 3 activity diagrams | first sketch | docs/ese/system_diagrams.md, activity_diagrams.md |
| Pthreads experiment (one follower) | initial experiment | src/platoon_threads.c |
| OpenMP experiment | initial experiment | src/platoon_openmp.c |
| Concurrency and synchronization | initial concept | docs/dps/concurrency_and_sync.md |
| Sequential multi-truck simulation | planned | issue #10 |
| Scheduling, tests, fault trees | planned | issues #17, #19, #20 |

## Next iteration
1. Sequential 5-truck simulation with link-loss scenario
2. Stability plot, unit tests for the protocol
3. Task set with measured execution times
4. Activity diagrams, constraints, fault trees
5. OpenMP benchmark on a multi-core machine

See docs/management/ for traceability, risks and review notes.
