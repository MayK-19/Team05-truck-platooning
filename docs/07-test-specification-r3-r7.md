# Phase 7 – Test specification for R3 to R7

Issue [#30](https://github.com/MayK-19/Team05-truck-platooning/issues/30) · Owner: Mayuresh Kumbhar · Reviewer: Daniel Rfaiee

**Status: proposal for team review.** `main` has no code yet, so issue #30 stays open until the tests run on the new implementation. To check that the cases can be executed, most of them were tried on the old DDS prototype (commit `a1b2e25`). Those results are in [section 5](#5-trial-on-the-old-prototype). They say nothing about the final product.

> Drafted with AI assistance (Claude), including the trial programs. The owner checks both before the merge.

## 1. Basis

| Input | Source | State |
|---|---|---|
| Requirements R3 to R7 | [PR #59](https://github.com/MayK-19/Team05-truck-platooning/pull/59) @ `f45c3ee` | In review |
| Scenarios S1 to S9, truck names T1 (leader) to T5 | [PR #60](https://github.com/MayK-19/Team05-truck-platooning/pull/60) @ `787c251` | In review |
| Success criteria SC2 to SC5, SC9 | [PR #72](https://github.com/MayK-19/Team05-truck-platooning/pull/72) @ `a4c0787` | In review |
| Verification references VT-03 to VT-07 | [PR #67](https://github.com/MayK-19/Team05-truck-platooning/pull/67) @ `b4f173e` | In review |
| Kinds of test: unit (validation), defect, component/interface | ESE semester project, Task 4 (slide 5, 10.11.26) | Course task |

If a value changes in these pull requests, the expected results here must change too.

## 2. Values used by the tests

**Agree these values before the first scored run**, so that a limit is not chosen to fit a result. "Fixed" means that the value is written in the requirement.

| Value | Setting | State |
|---|---|---|
| Base distance, gap limit | 5 m, 3 m | Fixed (R3, R4) |
| Control cycle and deadline | 100 ms | Fixed (R5) |
| Message timeout | 300 ms | Fixed (R7) |
| Time gap | 0.8 s CACC, 1.6 s ACC | Start values from PR #59; final values open |
| Gap tolerance | ±0.5 m | **Proposal** |
| Settling | Inside the tolerance at most 15 s after the last disturbance, then for 10 s without a break | **Proposal** |
| Start condition | All trucks at the same speed (10, 15, 20 and 25 m/s) and at their target gap | **Proposal** |
| Change to ACC | 300 to 400 ms after the last valid message was received | **Proposal**: 300 ms plus one cycle, as in SC4 |
| Return to CACC | At most 100 ms after the next valid message was received | **Proposal**: next control step |

The settling proposal is influenced by the trial: the prototype needed up to 10.0 s for a 5 m start error, and 15 s leaves a margin. The change to ACC needs a range because the follower checks its messages once per cycle, while a message can arrive at any time within a cycle.

## 3. What the implementation must provide

The tests can only be automatic if the program offers these four things. They are requests to #15, #16 and #20.

1. **A trace per truck and control step:** time (monotonic clock), step number, release time, completion time, position, speed, mode, target gap, measured gap, commanded acceleration, last accepted sequence number, accepted acceleration.
2. **One time base for gaps.** R4 is checked with positions of both trucks at the same simulation step, not with the gap one follower believes.
3. **Message faults per receiver.** S3 removes messages from T2 to T3 only. The loss must be created between sender and receiver, because R5 requires the sender to continue publishing.
4. **One shared function for the whole R6 rule:** sender, sequence number, accepted acceleration and timer. A unit test can then check all of them.

## 4. Test cases

Every case passes only if all expected results hold. The main automatic test of each requirement is **bold**.

### R3 – Target gap (VT-03, SC2)

| ID | Kind | Steps | Expected result |
|---|---|---|---|
| TC-R3-1 | Unit | Calculate the target gap at 0, 10 and 20 m/s in both modes | CACC 5, 13, 21 m; ACC 5, 21, 37 m |
| **TC-R3-2** | Component, S1 | Leader drives a constant 10 m/s, then 20 m/s in a second run. All gaps start 5 m too large. Run with 2 to 5 trucks, in CACC and in ACC | Every follower settles as defined in section 2 |

### R4 – Gap of at least 3 m (VT-04, SC3)

Each case runs with 2 to 5 trucks and with all four start speeds. Record the smallest gap of every pair.

| ID | Kind | Steps | Expected result |
|---|---|---|---|
| TC-R4-1 | Component | S1; S2 with −3 m/s² for 2 s; S3 and S4 with a 10 s message loss at T3 | Every gap ≥ 3 m in every step |
| **TC-R4-2** | Component, S8 | Leader brakes with −6 m/s² to standstill | Every gap ≥ 3 m, also after standstill |
| TC-R4-3 | Defect | As TC-R4-2, but all messages are lost from the moment of braking, and in a second run from 1 s before | Every gap ≥ 3 m |

TC-R4-3 is the hardest case for R4: the trucks still have the small CACC gap and lose the message that announces the braking.

### R5 – Publication and deadline (VT-05, SC9)

| ID | Kind | Steps | Expected result |
|---|---|---|---|
| **TC-R5-1** | Interface, S1 and S3 | Subscribe to one truck and record its messages for at least 60 s, with and without message faults | One message per cycle, sequence number rises by 1, correct sender ID. Report the smallest and largest interval |
| TC-R5-2 | Component, S1 | Read release and completion of every control step from the trace, with 5 trucks | Completion − release ≤ 100 ms in every step. Report the maximum |

A measured maximum is not a worst-case execution time. The proof that the deadline always holds comes from the analysis in #25. The jitter is reported without a limit because R5 does not give one.

### R6 – Only new messages from the predecessor (VT-06, SC5)

Every message that must be ignored carries −6 m/s². A follower that accepts one therefore brakes visibly.

| ID | Kind | Steps | Expected result |
|---|---|---|---|
| TC-R6-1 | Unit | Give the shared function the numbers 42, 42, 41, 43 | 42 accepted, 42 and 41 ignored (timer not reset), 43 accepted |
| **TC-R6-2** | Defect, S5 | Send valid messages, plus messages from another truck with much higher numbers | Acceleration unchanged, mode stays CACC, next valid message accepted |
| **TC-R6-3** | Defect, S5 | Stop the valid messages. Send only the last number again; in a second run send only an older number | Acceleration is not taken over. ACC starts as in TC-R7-3, so the timer was not reset |
| TC-R6-4 | Defect | Send a valid message in every cycle, each followed at once by the same old number | Mode stays CACC, because a valid message arrived in every cycle |

### R7 – Timeout and recovery (VT-07, SC4)

Radar stays available in all cases. Radar loss belongs to R12 (#32).

| ID | Kind | Steps | Expected result |
|---|---|---|---|
| TC-R7-1 | Unit | One valid message, then control steps at 100, 200 and 300 ms without one, then the next number | CACC, CACC, ACC, CACC |
| TC-R7-2 | Unit | Same radar values, received acceleration −6 and +2 m/s² | ACC gives the same command for both; CACC does not |
| **TC-R7-3** | Defect, S3 and S4 | Stop all messages to one follower during steady driving, then send valid ones again | Change to ACC and return to CACC within the limits of section 2. In ACC the target gap uses the ACC time gap |

### Where the cases are implemented

This page defines the cases for R3 to R7. To avoid writing a test twice, the related issues implement them: TC-R3-1 and TC-R7-2 fit #31, TC-R6-1 and TC-R7-1 are the unit test planned in #16, TC-R6-2 to TC-R6-4, TC-R7-3 and TC-R4-3 fit #32, and TC-R5-1 fits #33. TC-R3-2, TC-R4-1, TC-R4-2 and TC-R5-2 stay in #30. The files go into `tests/` once `src/` exists; the CI test job fails if `tests/` has files and there is nothing to build.

## 5. Trial on the old prototype

Run on 22 December 2026 with [tools/r3_r7_trial/run.sh](../tools/r3_r7_trial/run.sh) (Ubuntu 24.04, gcc 13.3.0, Cyclone DDS 0.10.4). `trial_model.c` uses the unchanged truck logic in a simple step-by-step simulation. `trial_dds.c` plays the leader for one unchanged follower process and observes it from outside over DDS.

| Case | Result on `a1b2e25` | Observed |
|---|---|---|
| TC-R3-1 | Pass | All six values correct |
| TC-R3-2 | Pass | Inside ±0.5 m after 8.7 to 10.0 s |
| TC-R4-1 | Pass | Smallest gap 8.20 m (S2 at 10 m/s) |
| TC-R4-2 | Pass | Smallest gap 5.02 m (T5, 25 m/s) |
| TC-R4-3 | Pass | Smallest gap **4.32 m** (T2, 10 m/s, messages lost with the braking) |
| TC-R5-1 | **Fail** | 60 messages in 90 cycles. The prototype simulates the broken link by not sending for 3 s |
| TC-R5-2 | Not run | The prototype records no release or completion times |
| TC-R6-1 | Pass | Numbers handled as expected |
| TC-R6-2 | Pass | No change of acceleration |
| TC-R6-3 | Pass | ACC after about 350 ms for repeated and for older numbers |
| TC-R6-4 | **Fail** | Follower changes to ACC although a valid message arrives in every cycle |
| TC-R7-1, TC-R7-2 | Pass | As expected |
| TC-R7-3 | Pass | ACC about 350 ms after the last valid message, CACC about 50 ms after the next one |

The TC-R5-1 trial lasted 9 s instead of 60 s and checked only the number of messages. The measured times include the 50 ms offset between sender and follower that the trial sets on purpose.

To check that the cases can find errors, seven faults were put into copies of `platoon.h`, one at a time: timeout of 4 cycles, repeated numbers accepted, older numbers accepted, message acceleration used in ACC, base distance 2 m, equal time gaps, and braking limited to −4 m/s². At least one model case failed for each of them.

### Findings for the new implementation

| ID | Finding | Proposal | For |
|---|---|---|---|
| T1 | Message loss is created in the sender, which breaks R5 and always affects every follower | Create loss per receiver (section 3, point 3) | #15, #20 |
| T2 | The reader keeps only the last message per truck. An old message that arrives after a valid one in the same cycle replaces it before the follower checks the number (TC-R6-4) | Keep several messages per truck, or check every message on arrival. Decide in the QoS design | #11, #16 |
| T3 | The sender check is inside `main()` of the DDS program, so no unit test can reach it | Put the whole R6 rule into the shared function (section 3, point 4) | #16 |
| T4 | The follower prints a gap from two different moments: 19.0 m at 20 m/s while its controller uses 21.0 m | Calculate gaps from one time base (section 3, point 2) | #15 |
| T5 | At 20 m/s the change to ACC raises the target gap from 21 m to 37 m at once, and the follower brakes with −3.2 m/s² although nothing happened on the road | Consider raising the target gap gradually | #12 |

T2 needs an old message to arrive late, for example from a sender that repeats data. How often this happens on a real link was not measured.

## 6. Limits

- The trial model has no radar noise, no braking delay and no truck length, as in the [control design](https://github.com/MayK-19/Team05-truck-platooning/blob/5b73c32/docs/agile/12-control-behaviour-design.md), section 6. The gaps in section 5 are therefore optimistic.
- The tests cover the listed start conditions only. They do not prove R4 for every possible situation.
- How the sequence check starts after a sender restarts or the predecessor changes is open in PR #59. A test case follows when the rule is agreed.

## 7. Recording results

For each run on the new implementation, store the commit, the configuration, the command and the complete output, and update the result in the traceability matrix (#42). A failed case stays recorded as failed.
