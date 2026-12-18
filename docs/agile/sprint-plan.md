# Sprint plan and workload

Generated from `.github/backlog/issues.json` when the board was created. The live status is always on the **Projects** board and in the **Milestones**; this page is the plan.

Sprint length: 2 weeks. Dates are set by the team at sprint planning (they depend on the deadline).

## Sprints

| Sprint | Goal | Issues |
|---|---|---|
| 1 | Phases 1 to 4: problem, requirements, models, technical design (DONE) | 11 |
| 2 | Phase 5 core: DDS integration, message check, SafeStop, baseline improvements, build and CI | 6 |
| 3 | Phase 5 rest (QoS, join, leave, emergency) and Phase 6 (timing and performance) | 9 |
| 4 | Phase 7: tests, safety analysis, stability | 10 |
| 5 | Phase 8: full run, evaluation against the baseline, results | 5 |
| 6 | Phase 9: IEEE paper, slides, repository cleanup, contribution record | 12 |

## Workload per member

| Member | Area | Issues owned | Open now | Reviews |
|---|---|---|---|---|
| Devashish Despande | communication | 11 | 9 | 11 |
| Deepa Halapeti | control | 10 | 8 | 11 |
| Prasad Hule | concurrency | 11 | 9 | 11 |
| Mayuresh Kumbhar | testing | 9 | 7 | 11 |
| Daniel Rfaiee | models-safety | 12 | 9 | 9 |

## All tasks by phase

Issue numbers are assigned by GitHub when the backlog is created (they follow this order).

| Phase | Task | Owner | Reviewer | Sprint | Priority | Req. |
|---|---|---|---|---|---|---|
| 1 | Problem statement and motivation | Prasad Hule | Mayuresh Kumbhar | 1 | high | - |
| 1 | Objectives, scope and success criteria | Mayuresh Kumbhar | Daniel Rfaiee | 1 | medium | - |
| 2 | Requirements R1 to R14 with verification method | Daniel Rfaiee | Devashish Despande | 1 | high | R1-R14 |
| 2 | System boundary, actors, use cases and operating scenarios | Daniel Rfaiee | Deepa Halapeti | 1 | high | R1,R8,R14 |
| 3 | Block diagrams and follower context | Daniel Rfaiee | Devashish Despande | 1 | high | - |
| 3 | State machine and activity diagrams | Deepa Halapeti | Prasad Hule | 1 | high | R7,R12 |
| 3 | Sequence diagrams (normal, lost messages, join) | Devashish Despande | Deepa Halapeti | 1 | medium | R5-R8 |
| 4 | Communication architecture: DDS decision, topics, QoS | Devashish Despande | Deepa Halapeti | 1 | high | R5,R6,R7 |
| 4 | Control behaviour design | Deepa Halapeti | Prasad Hule | 1 | high | R3,R4,R9 |
| 4 | Concurrency, synchronization and timing design | Prasad Hule | Mayuresh Kumbhar | 1 | high | R10,R11 |
| 4 | OpenMP use and performance approach | Mayuresh Kumbhar | Daniel Rfaiee | 1 | medium | R11 |
| 5 | DDS integration: one process per truck, topics, QoS | Devashish Despande | Prasad Hule | 2 | high | R2,R5 |
| 5 | Shared message check (sequence number and 300 ms timeout) | Devashish Despande | Deepa Halapeti | 2 | high | R6,R7 |
| 5 | Controller improvements and SafeStop on radar loss | Deepa Halapeti | Devashish Despande | 2 | high | R9,R12 |
| 5 | Improve the Pthreads baseline (structure, clean shutdown) | Prasad Hule | Mayuresh Kumbhar | 2 | high | R10 |
| 5 | Improve the OpenMP speed test | Mayuresh Kumbhar | Daniel Rfaiee | 2 | medium | R11 |
| 5 | Build system, run scripts and CI build | Prasad Hule | Mayuresh Kumbhar | 2 | medium | - |
| 5 | Use DDS Deadline and Liveliness QoS for the 300 ms timeout | Devashish Despande | Deepa Halapeti | 3 | medium | R7 |
| 5 | Join and leave of a truck | Deepa Halapeti | Devashish Despande | 3 | medium | R8 |
| 5 | Emergency brake message and follower response | Devashish Despande | Daniel Rfaiee | 3 | medium | R14 |
| 5 | Implementation notes: design-to-code table | Daniel Rfaiee | Prasad Hule | 3 | low | - |
| 6 | Measure WCET of each task and check RMS | Prasad Hule | Mayuresh Kumbhar | 3 | high | - |
| 6 | OpenMP speed-up and scaling measurements | Mayuresh Kumbhar | Deepa Halapeti | 3 | medium | R11 |
| 6 | DDS message delay and jitter measurement | Devashish Despande | Prasad Hule | 3 | medium | R5 |
| 6 | Control step cost and period check | Deepa Halapeti | Daniel Rfaiee | 3 | medium | R5 |
| 6 | Write the timing and performance results (docs/06) | Prasad Hule | Devashish Despande | 3 | medium | - |
| 7 | Test cases for R3 to R7 | Mayuresh Kumbhar | Daniel Rfaiee | 4 | high | R3-R7 |
| 7 | Unit tests for control(), desired_gap(), move_truck() | Deepa Halapeti | Mayuresh Kumbhar | 4 | high | R3,R9 |
| 7 | Defect tests: message loss, repeat, radar loss, link recovery | Mayuresh Kumbhar | Devashish Despande | 4 | high | R6,R7,R12 |
| 7 | Component and interface tests for the DDS topics | Devashish Despande | Mayuresh Kumbhar | 4 | medium | R5,R6 |
| 7 | Data-race check with ThreadSanitizer | Prasad Hule | Deepa Halapeti | 4 | high | R10 |
| 7 | Stability check with 5 trucks | Deepa Halapeti | Prasad Hule | 4 | high | R13 |
| 7 | Fault tree: follower hits the truck in front | Daniel Rfaiee | Devashish Despande | 4 | high | R4,R12 |
| 7 | Fault tree: follower trusts old data | Daniel Rfaiee | Prasad Hule | 4 | high | R6,R7 |
| 7 | Parametric and internal block diagram | Daniel Rfaiee | Deepa Halapeti | 4 | medium | R3,R4 |
| 7 | Inspection of requirements, models and code (checklist) | Daniel Rfaiee | Devashish Despande | 4 | medium | all |
| 8 | Full run: 5 trucks, scenarios S1 to S9 | Prasad Hule | Deepa Halapeti | 5 | high | all |
| 8 | Evaluation: improved implementation versus baseline | Mayuresh Kumbhar | Daniel Rfaiee | 5 | high | all |
| 8 | Results versus requirements and traceability matrix | Daniel Rfaiee | Devashish Despande | 5 | medium | all |
| 8 | Communication results: DDS behaviour under message loss | Devashish Despande | Mayuresh Kumbhar | 5 | medium | R5-R7 |
| 8 | Control results and tuning notes | Deepa Halapeti | Prasad Hule | 5 | medium | R3,R4,R13 |
| 9 | IEEE paper: introduction, problem and requirements | Daniel Rfaiee | Prasad Hule | 6 | high | - |
| 9 | IEEE paper: communication and DDS | Devashish Despande | Deepa Halapeti | 6 | high | - |
| 9 | IEEE paper: control and stability | Deepa Halapeti | Mayuresh Kumbhar | 6 | high | - |
| 9 | IEEE paper: concurrency, timing and performance | Prasad Hule | Devashish Despande | 6 | high | - |
| 9 | IEEE paper: verification, evaluation and conclusion | Mayuresh Kumbhar | Daniel Rfaiee | 6 | high | - |
| 9 | GitHub repository cleanup, README and final tags | Prasad Hule | Mayuresh Kumbhar | 6 | medium | - |
| 9 | Final presentation slides (every member prepares own part) | Daniel Rfaiee | Prasad Hule | 6 | medium | - |
| 9 | Individual contribution record: Devashish Despande | Devashish Despande | Deepa Halapeti | 6 | medium | - |
| 9 | Individual contribution record: Deepa Halapeti | Deepa Halapeti | Prasad Hule | 6 | medium | - |
| 9 | Individual contribution record: Prasad Hule | Prasad Hule | Mayuresh Kumbhar | 6 | medium | - |
| 9 | Individual contribution record: Mayuresh Kumbhar | Mayuresh Kumbhar | Daniel Rfaiee | 6 | medium | - |
| 9 | Individual contribution record: Daniel Rfaiee | Daniel Rfaiee | Devashish Despande | 6 | medium | - |
