# Sprint 1 Review: Final Package

Truck Platooning (DPS + ESE). One team, one story. No code is shown in this review.

---

## Part 1. What has been done so far

"Done" here means a first draft exists. Nothing is validated yet.

| Area | Task | Result | Status |
|---|---|---|---|
| Team and process | Work areas, ownership, issues, review ring | 20 issues with owner, reviewer and acceptance criteria, traceability table, risk list | drafted |
| Requirements | ESE Task 1 | 20 requirements (15 Must, 5 Planned), each with owner and verification method | drafted |
| Communication (DPS 1) | Data, signals, events, protocol | Local vs. exchanged data, 5 message types, handling of loss, delay, duplicates and reordering, communication state machine, join sequence diagram | initial concept |
| Control (DPS 2) | Distance keeping, robustness | Time-gap policy, CACC and radar-only ACC, fallback on communication loss, mode state machine, assumptions named | initial concept |
| Concurrency (DPS 3) | Mapping to Pthreads and OpenMP | Thread structure, shared data identified, mutex plan, OpenMP for many trucks, shared memory vs. distributed discussed | initial concept |
| Time (DPS C.5) | Clocks | Own-clock timeouts, sequence numbers, no clock synchronization needed for control | initial concept |
| Models (ESE 1) | SysML analysis | Requirements overview, 6 use cases, context diagram (13 blocks), block structure, 4 sequence diagrams, 2 state machines, 3 activity diagrams | first sketch |
| Code | Small experiments in `src/` | One Pthreads and one OpenMP experiment. Not shown in the review | initial experiment |

**Not started:** multi-truck simulation, stability evidence, scheduling and WCET, tests and inspections, fault trees with probabilities, parametric and allocation diagrams, internal block diagrams, hardware mapping, paper.

---

## Part 2. What is in GitHub

```
README.md                      overview, team, workflow, status table
CONTRIBUTING.md                branch, PR and review rules
.github/                       PR template, issue template
docs/
  ese/
    requirements_v0.1.md       20 requirements
    analysis_model_draft.md    use cases, blocks, hazards (short)
    system_diagrams.md         requirements overview, use cases, context, blocks, sequence, state machines
    activity_diagrams.md       3 activity diagrams
  dps/
    protocol_spec.md           communication concept
    control_concept.md         control concept, mode state machine
    concurrency_and_sync.md    threads, shared data, hardware notes
  management/
    traceability.md            requirement to issue to artifact
    risks.md                   risks and questions for stakeholders
    review_script.md           this package
src/                           two small experiments (not shown)
tools/setup_github.sh          creates labels, milestones and the 20 issues
models/ tests/ final/          placeholders for later
```

**Board:** columns Backlog, In progress, In review, Done. Sprint 1 and Sprint 2 milestones. Labels ESE, DPS, modeling, implementation, verification, risk.

**Who owns what (README table):**

| Member | Work area |
|---|---|
| M1 | V2V communication and protocol |
| M2 | Platoon control and stability |
| M3 | Real-time execution and synchronization |
| M4 | Parallel performance and verification |
| M5 | Requirements, architecture and safety (ESE only) |

---

## Part 3. What to show, in order

| # | Show | Who | Time |
|---|---|---|---|
| 1 | README status table | A | 0:30 |
| 2 | Project board | A | 0:45 |
| 3 | Issue #7 (REQ-COM-03): owner, reviewer, acceptance criteria | A | 0:45 |
| 4 | Traceability table, then one merged PR with a review comment | A | 1:00 |
| 5 | Contributors or commit history | A | 0:20 |
| 6 | Communication state machine (`protocol_spec.md`) | B | 1:00 |
| 7 | Truck mode state machine (`control_concept.md`) | B | 1:00 |
| 8 | Context diagram, then one activity diagram (communication failure) | C | 1:15 |
| 9 | Risks and the three questions (`risks.md`) | C | 0:30 |

Do not scroll through documents. Show a diagram, say one sentence, and move on. Do not show code.

---

## Part 4. Final script

### A, opening (1 min)
"We are building a software simulation of a truck platoon. One leader truck is driven by a person. Several driverless follower trucks keep a safe distance behind it, using radar and wireless messages. We combine the ESE and DPS tasks in one project. Today we show our first iteration: what we have started, what we have decided so far, and what is still open. Everything we show is a draft."

### A, how we work (2 min)
"We divided the tasks inside the team, but we manage everything together in GitHub. We turned the tasks from both project descriptions into issues, each with an owner, a reviewer and acceptance criteria. [Show board.] For example, this issue covers detecting lost communication within 300 milliseconds. [Open issue #7.] It is linked to a requirement and to our protocol draft in this table. [Traceability.] Every change goes through a pull request that another member reviews. [Show one PR.] You can see that all of us have contributed. [Contributors.]"

### B, communication, control, concurrency (3 min)
"First, communication. We identified what the trucks must exchange: mainly the speed and acceleration of the truck in front. Own speed and the distance come from local sensors. We drafted a small protocol with a periodic status message, join, leave and emergency braking. [Show communication state machine.] For an unreliable wireless link, we use sequence numbers against duplicates and reordering, and a timeout of about 300 milliseconds to detect lost messages. Each truck measures time on its own clock, so we don't think we need clock synchronization for control.

Second, control. Each truck keeps a distance that grows with its speed. If communication fails, the truck falls back to radar only and increases the gap. [Show mode state machine.] So the safe distance does not depend on communication, only the performance does. We have not shown stability yet. That is a goal for the next iteration.

Third, concurrency. We keep the functional behaviour separate from the concurrency. Each truck has periodic activities for communication, control, sensors and monitoring, which fit Pthreads. Updating many trucks in a loop fits OpenMP, with a reduction for the smallest gap. We identified the shared data: the last received message, the vehicle state, the acceleration command and the mode. We plan a mutex for it, so the monitor sees a consistent state. Our prototype will be a shared-memory simulation with a simulated channel, and we know that is not the same as a genuinely distributed system. The implementation itself comes in the next iteration."

### C, models, open points, questions (2 min)
"We wrote 20 requirements together, 15 essential and 5 planned. Each has an owner and a verification method. On the ESE side we sketched use cases, a context diagram with 13 blocks, sequence diagrams and three activity diagrams. [Show context diagram and one activity diagram.] These are first versions, and we still have to review them and redraw them in a modeling tool.

To be clear about the status: the multi-truck simulation, scheduling analysis, tests, fault trees, and the constraint and allocation diagrams are planned but not started. Stability is not proven.

We have three questions for you. [Show risks file.] First, is a documented or virtual hardware mapping, for example in Tinkercad, enough for ESE Task 2, or do you expect a physical prototype? Second, how strict should the stability argument be? Third, is a simulated communication channel inside one program acceptable for the DPS part?"

### Everyone, next steps (2 min)
"In the next iteration we will build a sequential simulation of five trucks with a communication-loss scenario and check the smallest gap. Then we will produce a stability plot, first unit tests, a task set with measured execution times, and compare sequential, Pthreads and OpenMP versions. We will write the agreed items into our backlog after this meeting."

**If you have only 8 minutes:** drop the activity diagram, the second state machine and the risks file. Say the three questions out loud. Keep the PR with a review, the traceability link and the questions.

---

## Part 5. Team decisions, limits and answers

**Three decisions (everyone knows them)**

| We decided | Because | Alternative we considered |
|---|---|---|
| Timeouts use each truck's own clock | No clock synchronization needed for control | Cristian or Berkeley synchronization |
| Time-gap policy with radar-only fallback | The safe gap does not depend on communication | Fixed distance policy |
| Pthreads for periodic activities, OpenMP for loops over many trucks | Fits the kind of work | Using only one of them |

**Three limits to say openly:** stability not proven, prototype is a shared-memory simulation, simulation, scheduling, tests and fault trees are not started.

**If asked about code:** "We have a small initial experiment in the repo. We're not showing it today, because we want to finalize the models first."

**Reserve answers (any member)**

| If asked | Short answer |
|---|---|
| Local vs. exchanged data? | Local: own speed, radar gap. Exchanged: predecessor acceleration and mode. |
| Lost, delayed, duplicate messages? | Sequence numbers and a 300 ms timeout on the receiver's clock. |
| Communication failure? | Switch to radar only with a larger gap. Back after valid messages return. |
| Is it stable? | Not proven yet. Next step is a simulation with 5 trucks. |
| Pthreads vs. OpenMP? | Pthreads for periodic activities, OpenMP for loops over many trucks. |
| Shared memory vs. distributed? | Ours is a shared-memory simulation with a simulated channel. |
| Race conditions? | Beacon data, vehicle state, command and mode, protected by a mutex. |
| Cristian or Berkeley? | Not needed for control. Maybe for comparing logs. |
| Hardware? | Software simulation only. Mapping as a table. Is that enough? |
| Who did what? | Tasks are divided as in the README. Every member reviews others' work through pull requests. |

---

## Part 6. Checklist before the meeting

**GitHub**
- [ ] Repo created, all 5 members added as collaborators
- [ ] First commit with README, CONTRIBUTING, templates and empty folders
- [ ] `bash tools/setup_github.sh` run once (usernames filled in), 20 issues exist
- [ ] Board created with the 20 issues
- [ ] At least 3 or 4 PRs merged, from different members, each with a review comment
- [ ] Every member has at least one commit
- [ ] README has real names and GitHub usernames
- [ ] Status table matches what is in the repo

**Content**
- [ ] Every Mermaid diagram renders on GitHub
- [ ] Issue #7, traceability table and one PR are open in browser tabs
- [ ] Each member has read their own files and the team agreed on the three decisions

**Team**
- [ ] Teach-back round (20 min), everyone explains their area to the others
- [ ] Dry run with a timer
- [ ] The three questions for the professors are agreed
