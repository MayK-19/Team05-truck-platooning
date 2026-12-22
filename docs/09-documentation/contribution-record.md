# Individual contribution records

One section per member. Each member writes only their own section.

## Mayuresh Kumbhar

| | |
|---|---|
| Area | OpenMP, performance, testing ([working agreement](../agile/working-agreement.md)) |
| Record issue | [#55](https://github.com/MayK-19/Team05-truck-platooning/issues/55) |

### 1. Pull requests

All four are open. None has been reviewed by a team member or merged, so none counts as done under our Definition of Done.

| PR | Issue | Content | Commits | Origin |
|---|---|---|---|---|
| [#71](https://github.com/MayK-19/Team05-truck-platooning/pull/71) | [#70](https://github.com/MayK-19/Team05-truck-platooning/issues/70) | Inspection of the state machines and sequence diagrams: 31 findings on signals, events and messages | [`9e41a99`](https://github.com/MayK-19/Team05-truck-platooning/commit/9e41a99) | A |
| [#72](https://github.com/MayK-19/Team05-truck-platooning/pull/72) | [#5](https://github.com/MayK-19/Team05-truck-platooning/issues/5) | Objectives per phase, scope, and 17 success criteria | [`a4c0787`](https://github.com/MayK-19/Team05-truck-platooning/commit/a4c0787) | A |
| [#73](https://github.com/MayK-19/Team05-truck-platooning/pull/73) | [#30](https://github.com/MayK-19/Team05-truck-platooning/issues/30) | 14 test cases for R3 to R7, and trial programs run on the old DDS prototype | [`38a2b45`](https://github.com/MayK-19/Team05-truck-platooning/commit/38a2b45), [`8ac42f9`](https://github.com/MayK-19/Team05-truck-platooning/commit/8ac42f9) | A |
| [#74](https://github.com/MayK-19/Team05-truck-platooning/pull/74) | [#26](https://github.com/MayK-19/Team05-truck-platooning/issues/26) | Repeatable OpenMP benchmark, raw data and evaluation | [`31216fb`](https://github.com/MayK-19/Team05-truck-platooning/commit/31216fb), [`1d3b311`](https://github.com/MayK-19/Team05-truck-platooning/commit/1d3b311), [`22b663d`](https://github.com/MayK-19/Team05-truck-platooning/commit/22b663d) | A |

Limits that matter when quoting these results:

- **OpenMP ([#74](https://github.com/MayK-19/Team05-truck-platooning/pull/74)):** the speed-up of 4.25 on 4 threads was measured on a 4-CPU cloud machine with the Sprint 1 baseline, not on the new implementation. A second benchmark gave 3.73. The result for 8 threads (1.72) needs a machine with at least 8 hardware threads.
- **Tests ([#73](https://github.com/MayK-19/Team05-truck-platooning/pull/73)):** 11 of the 13 cases that were run pass on the old prototype. TC-R5-1 and TC-R6-4 fail, and TC-R5-2 was not run. [#30](https://github.com/MayK-19/Team05-truck-platooning/issues/30) stays open until the tests run on the new implementation.

### 2. Reviews and coordination

| Date | Work | Result | Origin |
|---|---|---|---|
| 11 Dec | Merged Daniel's [#1](https://github.com/MayK-19/Team05-truck-platooning/pull/1) ([`c974de7`](https://github.com/MayK-19/Team05-truck-platooning/commit/c974de7)) | Merged without a written review | M |
| 18 Dec | [#4](https://github.com/MayK-19/Team05-truck-platooning/issues/4): asked Prasad for more updates and reopened the issue | Issue still open | M |
| 22 Dec | Review of [#63](https://github.com/MayK-19/Team05-truck-platooning/pull/63), H1 fault tree | Changes requested, mainly because ESE Task 5 asks for probabilities | A |
| 22 Dec | Review of [#64](https://github.com/MayK-19/Team05-truck-platooning/pull/64), H2 and H3 fault trees | Changes requested, same main reason | A |
| 22 Dec | Review of [#66](https://github.com/MayK-19/Team05-truck-platooning/pull/66), follower control inspection | Comment only, no approval. Reports a possible false SafeStop in the prototype | A |
| 22 Dec | Comment on [#4](https://github.com/MayK-19/Team05-truck-platooning/issues/4) to separate its content from [#5](https://github.com/MayK-19/Team05-truck-platooning/issues/5) | No reply yet | A |

### 3. Other commits

| Date | Commit | Content | Where | Origin |
|---|---|---|---|---|
| 1 Dec | [`d962797`](https://github.com/MayK-19/Team05-truck-platooning/commit/d962797) | Created the repository README | `main` | M |
| 1 Dec | [`1103db8`](https://github.com/MayK-19/Team05-truck-platooning/commit/1103db8) | First draft of the project: requirements, protocol, control concept, diagrams, risks, traceability, a Pthreads and an OpenMP program (20 files) | `v2026_12_1` | M |
| 1 Dec | [`d879352`](https://github.com/MayK-19/Team05-truck-platooning/commit/d879352) | README: member names entered for areas, owners and reviewers | `main` | M |
| 1 Dec | [`c37662d`](https://github.com/MayK-19/Team05-truck-platooning/commit/c37662d), [`a5d0259`](https://github.com/MayK-19/Team05-truck-platooning/commit/a5d0259), [`0f8e820`](https://github.com/MayK-19/Team05-truck-platooning/commit/0f8e820), [`0f382ce`](https://github.com/MayK-19/Team05-truck-platooning/commit/0f382ce) | Shortened the titles of four documents | `main` | M |
| 18 Dec | [`eb65f82`](https://github.com/MayK-19/Team05-truck-platooning/commit/eb65f82), [`121945b`](https://github.com/MayK-19/Team05-truck-platooning/commit/121945b), [`4c21e40`](https://github.com/MayK-19/Team05-truck-platooning/commit/4c21e40) | README title changed for a demo and changed back, no net effect | `Devashish_D` | M |

- The draft in [`1103db8`](https://github.com/MayK-19/Team05-truck-platooning/commit/1103db8) is superseded and is not our baseline. It covers the areas of all five members and says that each member wrote the requirements of their own area. The commit alone is therefore not evidence that Mayuresh wrote all of it.
- The OpenMP program in the tag `baseline-sprint1` was committed by Prasad ([`195e96c`](https://github.com/MayK-19/Team05-truck-platooning/commit/195e96c)). It differs from the one in [`1103db8`](https://github.com/MayK-19/Team05-truck-platooning/commit/1103db8). It is not listed as Mayuresh's work, although OpenMP is his area.

### 4. Assigned issues

| Issue | Task | State on 22 December |
|---|---|---|
| [#5](https://github.com/MayK-19/Team05-truck-platooning/issues/5) | Objectives, scope and success criteria | PR [#72](https://github.com/MayK-19/Team05-truck-platooning/pull/72) open |
| [#14](https://github.com/MayK-19/Team05-truck-platooning/issues/14) | OpenMP use and performance approach | Open, no PR |
| [#19](https://github.com/MayK-19/Team05-truck-platooning/issues/19) | Improve the OpenMP speed test | Open, no PR |
| [#26](https://github.com/MayK-19/Team05-truck-platooning/issues/26) | OpenMP speed-up and scaling | PR [#74](https://github.com/MayK-19/Team05-truck-platooning/pull/74) open |
| [#30](https://github.com/MayK-19/Team05-truck-platooning/issues/30) | Test cases for R3 to R7 | PR [#73](https://github.com/MayK-19/Team05-truck-platooning/pull/73) open, covers the specification only |
| [#32](https://github.com/MayK-19/Team05-truck-platooning/issues/32) | Defect tests | Open, no PR |
| [#41](https://github.com/MayK-19/Team05-truck-platooning/issues/41) | Evaluation: improved version versus baseline | Open, no PR |
| [#49](https://github.com/MayK-19/Team05-truck-platooning/issues/49) | IEEE paper: verification, evaluation and conclusion | Open, no PR |
| [#55](https://github.com/MayK-19/Team05-truck-platooning/issues/55) | This record | Draft |
| [#70](https://github.com/MayK-19/Team05-truck-platooning/issues/70) | Inspection of the behaviour models | PR [#71](https://github.com/MayK-19/Team05-truck-platooning/pull/71) open |

Named reviewer in the [sprint plan](../agile/sprint-plan.md) for: [#4](https://github.com/MayK-19/Team05-truck-platooning/issues/4), [#13](https://github.com/MayK-19/Team05-truck-platooning/issues/13), [#18](https://github.com/MayK-19/Team05-truck-platooning/issues/18), [#20](https://github.com/MayK-19/Team05-truck-platooning/issues/20), [#25](https://github.com/MayK-19/Team05-truck-platooning/issues/25), [#31](https://github.com/MayK-19/Team05-truck-platooning/issues/31), [#33](https://github.com/MayK-19/Team05-truck-platooning/issues/33), [#43](https://github.com/MayK-19/Team05-truck-platooning/issues/43), [#47](https://github.com/MayK-19/Team05-truck-platooning/issues/47), [#50](https://github.com/MayK-19/Team05-truck-platooning/issues/50), [#54](https://github.com/MayK-19/Team05-truck-platooning/issues/54).

