# Phase 5 - Implementation

> **Status: not started.** This page is filled by the tasks below. Do not write results here before they exist.

## Tasks

| Task | Owner | Reviewer | Sprint | Req. |
|---|---|---|---|---|
| DDS integration: one process per truck, topics, QoS | Devashish Despande | Prasad Hule | 2 | R2,R5 |
| Shared message check (sequence number and 300 ms timeout) | Devashish Despande | Deepa Halapeti | 2 | R6,R7 |
| Controller improvements and SafeStop on radar loss | Deepa Halapeti | Devashish Despande | 2 | R9,R12 |
| Improve the Pthreads baseline (structure, clean shutdown) | Prasad Hule | Mayuresh Kumbhar | 2 | R10 |
| Improve the OpenMP speed test | Mayuresh Kumbhar | Daniel Rfaiee | 2 | R11 |
| Build system, run scripts and CI build | Prasad Hule | Mayuresh Kumbhar | 2 | - |
| Use DDS Deadline and Liveliness QoS for the 300 ms timeout | Devashish Despande | Deepa Halapeti | 3 | R7 |
| Join and leave of a truck | Deepa Halapeti | Devashish Despande | 3 | R8 |
| Emergency brake message and follower response | Devashish Despande | Daniel Rfaiee | 3 | R14 |
| Implementation notes: design-to-code table | Daniel Rfaiee | Prasad Hule | 3 | - |

## Sections to write

1. How to build and run (one command per program)
2. DDS topics, QoS and start-up order as implemented
3. Design-to-code table (design decision → file and function)
4. Differences from the baseline (tag `baseline-sprint1`)
5. Known limits

Design this phase builds on: [Phase 4 - Technical design](04-technical-design.md).
