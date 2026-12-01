# Truck Platooning (DPS + ESE)

Semester project, FH Dortmund.

A **leader truck** is driven by a person. The **follower trucks** drive behind it automatically and keep a safe distance. Each follower uses its **radar** and **wireless messages** from the truck in front. If the messages stop, it uses only the radar and keeps a bigger distance.

Our prototype is a software simulation in C.

## Files

| File | Content |
|---|---|
| [docs/requirements.md](docs/requirements.md) | What the system must do, with status |
| [docs/communication.md](docs/communication.md) | Messages, state machine, sequence diagrams, time |
| [docs/control.md](docs/control.md) | How a truck keeps the distance |
| [docs/models.md](docs/models.md) | Use cases, blocks, activity diagrams (ESE) |
| [docs/concurrency.md](docs/concurrency.md) | Threads, mutex, OpenMP, performance, timing |
| [src/platoon.h](src/platoon.h) | Truck logic (no threads) |
| [src/platoon_threads.c](src/platoon_threads.c) | 3 trucks with Pthreads |
| [src/platoon_openmp.c](src/platoon_openmp.c) | Speed test with OpenMP |

## How to run (Linux or WSL)

```bash
cd src
gcc -Wall -pthread platoon_threads.c -o platoon_threads
./platoon_threads

gcc -Wall -O2 -fopenmp platoon_openmp.c -o platoon_openmp
./platoon_openmp
```

## Status (Sprint 1)

| Done (first version) | Ongoing | Planned |
|---|---|---|
| 14 requirements | Review of requirements and diagrams | Join, leave, emergency messages |
| Communication and control design | Testing the 300 ms timeout | Test cases |
| Use case, block, activity, sequence and state diagrams | | Stability check with 5 trucks |
| Pthreads simulation with 3 trucks | | Timing analysis (WCET, RMS) |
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
| #3 | Communication design | Data, state machine, sequence diagram | R5-R7 | Devashish Despande / Deepa Halapeti | High | #1 | Review |
| #4 | Distance control design | Formula and assumptions written | R3, R4, R9 | Deepa Halapeti / Prasad Hule | High | #1 | Review |
| #5 | Pthreads simulation | Runs with 3 trucks and stops cleanly | R10 | Prasad Hule / Mayuresh Kumbhar | High | #3, #4 | Review |
| #6 | OpenMP speed test | Same result with 1, 2, 4, 8 threads | R11 | Mayuresh Kumbhar / Daniel Rfaiee | Medium | #4 | Review |
| #7 | Detect lost messages | Follower switches to radar after 300 ms, tested | R7 | Devashish Despande / Deepa Halapeti | High | #3, #5 | In progress |
| #8 | Test cases | One test each for R3-R7 | R3-R7 | Mayuresh Kumbhar / Daniel Rfaiee | High | #5 | To do |
| #9 | Timing analysis | Execution times measured, RMS check | - | Prasad Hule / Mayuresh Kumbhar | Medium | #5 | To do |
| #10 | Fault tree and parametric diagram | 2 fault trees, 1 parametric diagram | R4, R12 | Daniel Rfaiee / Devashish Despande | Medium | #2 | To do |
| #11 | Stability check | 5 trucks, distance error does not grow | R13 | Deepa Halapeti / Prasad Hule | High | #5 | To do |
| #12 | Join, leave, emergency | Works in the simulation | R8, R14 | Devashish Despande / Deepa Halapeti | Medium | #7 | To do |

## Next sprint

1. Test the lost-message detection (#7) and write test cases (#8).
2. Run 5 trucks with hard braking and check stability (#11).
3. Measure task execution times (#9).
4. First fault tree (#10).

## Risks and open points

| Risk / open point | What we will do |
|---|---|
| We cannot prove stability mathematically yet | Show it by simulation first |
| Threads in one program are not a real distributed system | Later: one process per truck with network messages |
| Values (300 ms, control gains) are first guesses | Test them in the simulation |
| The ESE-only member needs input from the others | Short meeting before each work step |
