# H1 fault tree: follower strikes the preceding truck

H1 is contact between a follower and the truck directly ahead during braking in the straight-road point-vehicle simulation. Contact means a gap of zero or less. A measured gap between zero and 3 m violates R4 without meeting H1.

The tree uses the AND/OR and basic-event notation from the ESE Implementation lecture, printed slide 51 (PDF p. 48), and the probability and mitigation requirements of the ESE project brief, Task 5 (p. 6). Project references are [R4–R12](https://github.com/MayK-19/Team05-truck-platooning/pull/59), [S2–S6](https://github.com/MayK-19/Team05-truck-platooning/pull/60) and the [controller blocks](https://github.com/MayK-19/Team05-truck-platooning/pull/61).

[Editable draw.io tree](diagrams/fault_tree_h1.drawio)

![H1 fault tree with braking demand, relative closure and three OR branches](diagrams/fault_tree_h1.svg)

## What the gates mean

One exposure is one run of a following pair in the same lane. Evaluate the braking window from the start of the first qualifying predecessor brake command until both trucks stop or 10 s elapse, whichever comes first. The provisional study starts at 18–22 m/s with a positive gap. Use the same window and input distribution when comparing runs.

- **D, braking demand.** The predecessor commands at least 2 m/s² of deceleration for at least 100 ms. This threshold selects the runs for this study.
- **F, one or more contributors.** OR of the starting-condition branch, the sensing/control branch and the brake-application branch. H2 and H3 enter the sensing/control branch as transfers from [PR #64](https://github.com/MayK-19/Team05-truck-platooning/pull/64).
- **K, enough relative closure for contact.** In an independent replay, advance both trucks from their initial positions using their braking profiles, command timing and simulated actuator response. Before applying any contact-stop logic, compute how far the follower travels relative to the preceding truck. K is true if the largest relative closure in the window is at least the initial gap. The replay uses the motion inputs, rather than a collision flag or the measured minimum gap. Together, small effects can make K true.

**Modelled top event:** `H1 = D AND F AND K`. A contributor flag alone does not establish contact. Compare the modelled result with actual contact and with the separate R4 result in each run, including cases with no listed flag. Contact outside the listed paths indicates a gap in the tree or its thresholds.

**Minimal cut sets at this level:** `{D, K, E1}` through `{D, K, E8}`, plus `{D, K, H2}` and `{D, K, H3}`. The last two are transfer-level sets. Their underlying events are decomposed in PR #64. The sets describe the gate logic and can overlap within one run.

## Basic events

The thresholds here are provisional screening criteria for simulation review. R5 provides the 100 ms controller deadline. The other numeric thresholds below are study choices for fault sweeps.

| Event | When to flag it | Design and implementation measure |
|---|---|---|
| **E1. Short initial gap** | Measured gap at demand onset is below 15 m. | **Design:** check B09's target gap over the speed and braking envelope. **Implementation:** record starting speed and gap and sweep the initial gap in S2. |
| **E2. Strong predecessor brake profile** | The scenario configures a predecessor brake profile with peak deceleration above 6 m/s². Read the setting before the run. | **Design:** document the braking envelope and check it against the follower's R9 command limit. **Implementation:** log configured and applied predecessor braking in the S2 sweep. |
| **E3. Radar outage not flagged** | An injected radar outage lasts more than 200 ms without the radar-fault flag being raised. | **Design:** specify a detection bound under R12. **Implementation:** use elapsed sample time in B07 and log injection, detection and SafeStop entry in S6. |
| **E4. Update from the wrong sender used** | A CACC control step uses acceleration with a sender ID other than the assigned predecessor. | **Design:** enforce R6 at B02. **Implementation:** inject an update from a different sender in S5 and log the ID actually consumed by B10. |
| **E5. Brake command applied late** | The simulator starts applying a held brake command more than 100 ms after release, or still has not applied it when that interval expires. | **Design:** allocate and justify the delay budget from controller output to vehicle response. **Implementation:** stamp release and first application separately in the S2 fault run. |
| **E6. Brake response too weak** | On the first step applying a braking command, achieved deceleration magnitude is below 80% of the bounded command. | **Design:** check the assumed actuator response against the selected gap. **Implementation:** log commanded and applied acceleration in S2. A late start and weak response can both be present. |
| **E7. Controller output late or wrong** | A control step misses its 100 ms completion deadline (R5), or the resulting command differs by more than 1 m/s² from a single-step reference replay with the same inputs and mode. | **Design:** include scheduling and shared-data consistency in the controller analysis (R5/R10). **Implementation:** timestamp releases and completions, and compare the bounded command against a reference replay of the captured input snapshot. |
| **E8. Incorrect radar value stays usable** | Radar is marked usable while its reported gap differs from simulated ground truth by more than 2 m on two consecutive control steps. | **Design:** specify radar plausibility and freshness checks alongside the outage check. **Implementation:** freeze or bias the simulated gap and log validity and ground truth in an S6 variant. |

### Transfer inputs from PR #64

| Transfer | What H1 takes from the other tree | What to check |
|---|---|---|
| **H2. Expired cached acceleration used** | With usable radar, the controller still uses cached V2V acceleration after the permitted timeout window. Start timing from the last accepted valid predecessor update. R7 specifies 300 ms. The one-control-cycle tolerance raised in the [PR #64 review](https://github.com/MayK-19/Team05-truck-platooning/pull/64#discussion_r5009453883) is a study proposal. Use the same agreed tolerance in H2 and S3. | Replay S3 with V2V suppressed and radar usable. Log the last acceptance, step timing, mode and the cached value used in the command. |
| **H3. Stale received acceleration used** | A stale predecessor update passes validation and is used by CACC. This can occur before H2. Age and session rules are still being reviewed in PR #64. | Replay S5 with duplicate, reordered, delayed and earlier-session inputs. Log receipt, acceptance, age, sequence, session and actual use. Log rejection of a new session separately. |

H2 and H3 can occur in the same run. For example, an accepted duplicate can refresh the timer and change the control input. Count overlaps explicitly. H2 and H3 assume usable radar for the communication scenario. If both simulated streams are lost together, log a shared source failure and evaluate the radar/SafeStop branch as well. If a wrong-sender sample is also stale, retain both flags and count the run once in the union.

## Probability calculation

**Worked example with assumed counts.** The example sets `P(D) = 10%` as an assumed mix of one braking exposure per ten pair runs. It assigns 10,000 hypothetical braking windows to the mutually exclusive rows below. The row weights and K counts are chosen to demonstrate the calculation, with actuation delays exercised more often than wrong-sender acceptance and with explicit overlaps. They are placeholders for a defined simulation workload. No fleet probability or measured test result is implied.

The basic-event estimates given D are **E1 0.35%, E2 0.24%, E3 0.32%, E4 0.08%, E5 0.51%, E6 0.46%, E7 0.37% and E8 0.22%**. Each includes its overlap rows. The transfer estimates given D are **H2 0.36%, H3 0.27% and both 0.11%**, pending quantification in PR #64.

| Contributors flagged in the same window | Assumed windows given D | Of those, assumed K true |
|---|---:|---:|
| E1 only | 35 | 8 |
| E2 only | 24 | 7 |
| E3 only | 25 | 6 |
| E4 only | 8 | 0 |
| E5 only | 45 | 4 |
| E6 only | 40 | 7 |
| E7 only | 30 | 4 |
| E8 only | 22 | 4 |
| H2 only | 25 | 1 |
| H3 only | 16 | 1 |
| H2 and H3 | 11 | 2 |
| E3 and E7 | 7 | 2 |
| E5 and E6 | 6 | 3 |
| No listed contributor | 9,706 | 0 |
| **Total** | **10,000** | **49** |

- **OR:** `P(F | D) = 294 / 10,000 = 2.94%`. The H2/H3 union has 52 windows, counting their 11 shared windows once.
- **AND:** `P(K | D and F) = 49 / 294`. Therefore `P(H1 | D) = (294 / 10,000) × (49 / 294) = 0.49%`.
- **Exposure mixture:** `P(H1) = P(D) × P(H1 | D) = 0.049%` per hypothetical pair run. The conditional calculation does not assume independent events.

For simulation evidence, record all event flags, the independent replay result, actual contact, and minimum measured gap. Count joint flags from the same run and keep contact and R4 results in separate columns. Report the scenario distribution and use the observed count to update or challenge the assumptions. The reviewer’s [single-pair braking experiments](https://github.com/MayK-19/Team05-truck-platooning/pull/63#pullrequestreview-6450415383) help select fault thresholds for a sweep. They do not estimate how often faults occur.
