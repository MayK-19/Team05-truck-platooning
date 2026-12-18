# Phase 7 - Verification, validation and safety

> **Status: not started.** This page is filled by the tasks below. Do not write results here before they exist.

## Tasks

| Task | Owner | Reviewer | Sprint | Req. |
|---|---|---|---|---|
| Test cases for R3 to R7 | Mayuresh Kumbhar | Daniel Rfaiee | 4 | R3-R7 |
| Unit tests for control(), desired_gap(), move_truck() | Deepa Halapeti | Mayuresh Kumbhar | 4 | R3,R9 |
| Defect tests: message loss, repeat, radar loss, link recovery | Mayuresh Kumbhar | Devashish Despande | 4 | R6,R7,R12 |
| Component and interface tests for the DDS topics | Devashish Despande | Mayuresh Kumbhar | 4 | R5,R6 |
| Data-race check with ThreadSanitizer | Prasad Hule | Deepa Halapeti | 4 | R10 |
| Stability check with 5 trucks | Deepa Halapeti | Prasad Hule | 4 | R13 |
| Fault tree: follower hits the truck in front | Daniel Rfaiee | Devashish Despande | 4 | R4,R12 |
| Fault tree: follower trusts old data | Daniel Rfaiee | Prasad Hule | 4 | R6,R7 |
| Parametric and internal block diagram | Daniel Rfaiee | Deepa Halapeti | 4 | R3,R4 |
| Inspection of requirements, models and code (checklist) | Daniel Rfaiee | Devashish Despande | 4 | all |

## Sections to write

1. Verification plan: requirement → method → test
2. Inspection checklist and findings
3. Unit, defect, component and interface test results
4. Data-race check result
5. Stability check with 5 trucks
6. Fault trees (hazards H1 to H3) and mitigations

Design this phase builds on: [Phase 4 - Technical design](04-technical-design.md).
