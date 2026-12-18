# Truck Platooning (DPS + ESE) Demo 1

Semester project, FH Dortmund. A **leader truck** is driven by a person. **Follower trucks** drive behind it automatically and keep a safe distance, using their radar and wireless messages (DDS) from the truck in front.

**This repository starts empty on purpose.** We plan the work first: every phase and every task is a GitHub issue with an owner and a reviewer. The results (documents, diagrams, code, tests, paper) arrive on `main` through pull requests, one task at a time.

## Project lifecycle

| Phase | Content | Status |
|---|---|---|
| 1 | Problem definition | Not started |
| 2 | Requirements and system analysis (ESE) | Not started |
| 3 | System architecture and behaviour modelling (ESE + DPS) | Not started |
| 4 | Technical design and decisions (DPS + ESE) | Not started |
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

## Where the earlier work is

Drafts from Sprint 1 (problem definition, requirements, diagrams, technical design) are on the branch **`test`**. The Phase 1 to 4 issues point to the exact files. Each owner takes the draft, improves it and brings it to `main` with a pull request. The old Sprint 1 code (Pthreads and OpenMP) is in the tag `baseline-sprint1`.
