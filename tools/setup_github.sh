#!/usr/bin/env bash
# Run ONCE from the repo root after "gh auth login":  bash tools/setup_github.sh
# Creates labels, milestones and the Sprint 1/2 backlog as GitHub issues.
# Fill in the GitHub usernames first (leave empty to skip assignment).
M1=""; M2=""; M3=""; M4=""; M5=""

set -e
gh label create ESE            --color 1f77b4 --force
gh label create DPS            --color ff7f0e --force
gh label create modeling       --color 2ca02c --force
gh label create implementation --color d62728 --force
gh label create verification   --color 9467bd --force
gh label create risk           --color 8c564b --force
gh api repos/:owner/:repo/milestones -f title="Sprint 1" -f description="First review: status, backlog, first drafts" >/dev/null || true
gh api repos/:owner/:repo/milestones -f title="Sprint 2" -f description="Models, functional model, first concurrency experiments" >/dev/null || true

# usage: issue "title" "labels" "milestone" "assignee" "body"
issue() {
  local args=(--title "$1" --label "$2" --milestone "$3" --body "$5")
  [ -n "$4" ] && args+=(--assignee "$4")
  gh issue create "${args[@]}"
}
# Issues are created in order, so numbers match docs/management/traceability.md (#1 .. #20)

issue "Repo structure and folders" "ESE,DPS" "Sprint 1" "$M1" "**Goal:** folders, README, CONTRIBUTING.
**Acceptance:** structure exists, first PR reviewed by M2.
**Reviewer:** M2"
issue "Requirements list v0.1" "ESE,modeling" "Sprint 1" "$M5" "**Goal:** each member writes the requirements of their own area, M5 consolidates (20 requirements: 15 Must, 5 Planned).
**Acceptance:** committed in docs/ese, each requirement has owner and verification method, reviewed by M1.
**Reqs:** all. **Reviewer:** M1"
issue "Context and use case diagram" "ESE,modeling" "Sprint 1" "$M5" "**Goal:** SysML context and use cases, three chosen for refinement.
**Acceptance:** diagram committed, actors and use cases named.
**Reqs:** REQ-SYS-01/02. **Reviewer:** M2"
issue "Activity diagrams (join, follow, leave)" "ESE,modeling" "Sprint 2" "$M5" "**Goal:** three activity diagrams refining use cases.
**Acceptance:** first version committed (docs/ese/activity_diagrams.md), refine and review in Sprint 2. **Reqs:** COM, CTL. **Reviewer:** M1"
issue "Signals and events list" "DPS,modeling" "Sprint 1" "$M1" "**Goal:** table of data/signals/events, local vs. exchanged.
**Acceptance:** table in protocol spec. **Reqs:** REQ-COM-01..05. **Reviewer:** M2"
issue "Protocol spec" "DPS,modeling" "Sprint 1" "$M1" "**Goal:** message formats, timing, error handling for loss, delay, duplicates, reordering.
**Acceptance:** draft committed, join sequence diagram included. **Reqs:** REQ-COM-01..05. **Reviewer:** M3"
issue "Communication state machine" "DPS,ESE,modeling" "Sprint 1" "$M1" "**Goal:** join, leave, timeout transitions.
**Acceptance:** state machine with guards and actions, consistent with M2's mode machine. **Reqs:** REQ-COM-03/04. **Reviewer:** M5"
issue "Control concept and assumptions" "DPS,modeling" "Sprint 1" "$M2" "**Goal:** gap policy, control law, assumptions on latency, braking, sensors.
**Acceptance:** written concept, assumptions explicit. **Reqs:** REQ-CTL-01/02/04/05. **Reviewer:** M4"
issue "Truck mode state machine" "DPS,ESE,modeling" "Sprint 1" "$M2" "**Goal:** modes (leading, following CACC, degraded ACC, emergency, leaving).
**Acceptance:** all transitions with guard and action, comm-failure path shown. **Reqs:** REQ-CTL-03. **Reviewer:** M3"
issue "Functional C model (single thread)" "DPS,implementation" "Sprint 2" "$M2" "**Goal:** simulate N trucks, leader braking scenario.
**Acceptance:** runs, results documented. **Reqs:** REQ-CTL-01/02. **Reviewer:** M3"
issue "Pthreads skeleton" "DPS,implementation" "Sprint 1" "$M3" "**Goal:** comm, control, sensor, monitor threads.
**Acceptance:** compiles, runs, shuts down cleanly. **Reqs:** REQ-TIM-01, REQ-SYN-01. **Reviewer:** M4"
issue "OpenMP update with reduction" "DPS,implementation" "Sprint 2" "$M4" "**Goal:** parallel truck update and reduction (min gap, mean speed).
**Acceptance:** results identical to sequential version. **Reqs:** REQ-PRF-01. **Reviewer:** M3"
issue "Shared data and race analysis (C.4)" "DPS,modeling" "Sprint 1" "$M3" "**Goal:** list shared structures, race risks, sync choices.
**Acceptance:** table with reasons per mechanism. **Reqs:** REQ-SYN-01. **Reviewer:** M1"
issue "Time concept (C.5)" "DPS,modeling" "Sprint 2" "$M1" "**Goal:** physical vs. logical vs. simulation time; clock choices.
**Acceptance:** written concept with limits of global view. **Reqs:** REQ-COM-03. **Reviewer:** M2"
issue "Experiment plan (C.6)" "DPS,verification" "Sprint 1" "$M4" "**Goal:** metrics and method for sequential vs. Pthreads vs. OpenMP.
**Acceptance:** plan committed. **Reqs:** REQ-PRF-02. **Reviewer:** M3"
issue "Parametric constraints (5)" "ESE,modeling" "Sprint 2" "$M2" "**Goal:** five constraints (gap policy, braking distance, ...).
**Acceptance:** parametric diagram, allocation diagram started. **Reqs:** REQ-CTL. **Reviewer:** M5"
issue "Fault tree draft (2 hazards)" "ESE,verification" "Sprint 2" "$M5" "**Goal:** two hazards with at least 3 events each.
**Acceptance:** trees committed, probabilities added later. **Reqs:** REQ-SAF-01. **Reviewer:** M2"
issue "Risk and open-issue list" "risk" "Sprint 1" "$M3" "**Goal:** at least 5 risks with mitigation.
**Acceptance:** docs/management/risks.md reviewed by all."
issue "Task set and WCET approach (ESE Task 3)" "ESE,verification" "Sprint 1" "$M3" "**Goal:** periodic tasks with period and deadline; WCET method.
**Acceptance:** task table and chosen method documented. **Reqs:** REQ-TIM-01. **Reviewer:** M4"
issue "Test plan: 5 unit tests traced to requirements" "ESE,verification" "Sprint 1" "$M4" "**Goal:** test list with requirement trace.
**Acceptance:** table committed. **Reqs:** REQ-VER-01. **Reviewer:** M5"
echo "Done. Add the issues to your GitHub Project board (Projects tab, Add items)."
