# Working agreement

Short rules we all follow. The step-by-step guide is in [CONTRIBUTING.md](../../CONTRIBUTING.md).

## Roles

| Role | Who | What |
|---|---|---|
| Team member | all 5 | Owns issues, writes code or docs, reviews others |
| Area owner | one per area (see table) | Knows the area best, is the default reviewer for it |
| Sprint host | rotates every sprint | Runs planning and the retrospective, keeps the board tidy |

| Area | Owner |
|---|---|
| Communication (DDS) | Devashish Despande |
| Distance control | Deepa Halapeti |
| Pthreads, synchronization, timing | Prasad Hule |
| OpenMP, performance, testing | Mayuresh Kumbhar |
| Requirements, models, safety (ESE) | Daniel Rfaiee |

## Branches and merges

- One permanent branch: **`main`**. It is protected.
- One short-lived branch per issue: `<name>/<issue>-<short-title>`, for example `deepa/32-stability-check`.
- Merge with **"Create a merge commit"**, so every commit stays visible under its author.
- Delete the branch after the merge.

## Commits

- One logical change per commit.
- Message starts with the issue number: `#32 Add 5-truck scenario`.
- Own name and own GitHub email. Never commit someone else's work under your name.

## Reviews

- Every pull request has one reviewer who is not the author, named in the issue.
- Review within 2 working days. Say what is good, what must change, and why.
- Reviewers rotate, so everyone reviews and is reviewed.

## Sprint rhythm

| When | What | Result |
|---|---|---|
| Day 1 | Planning: take issues from the backlog, check the load is fair | Sprint column on the board is filled |
| Twice a week | 15-minute check-in: done, next, blocked | Cards move |
| Last day | Review (what is merged) and retrospective (what to improve) | `docs/agile/sprint-<n>.md` |

## Status words

| Status | Meaning |
|---|---|
| To do | In the sprint, not started |
| In progress | Branch exists, work started |
| Review | Pull request open |
| Done | Merged, issue closed |

## Fair workload

- Everyone has issues in every sprint of Phases 5 to 8, and at least one merged pull request per sprint.
- A task that is blocked for more than 3 days is raised at the check-in and re-assigned if needed.
