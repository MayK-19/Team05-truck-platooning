# H2 and H3 fault trees: stale follower data

Issue #37 covers the routine predecessor acceleration used by the follower. These are working definitions of the related hazards listed in the [original requirements](https://github.com/MayK-19/Team05-truck-platooning/blob/fc623d1/docs/02-requirements.md). The trees use the proposed R6 and R7 in [PR #59](https://github.com/MayK-19/Team05-truck-platooning/pull/59), scenarios S3–S5 in [PR #60](https://github.com/MayK-19/Team05-truck-platooning/pull/60) and blocks B02, B08 and B10 in [PR #61](https://github.com/MayK-19/Team05-truck-platooning/pull/61).

| Hazard | What to look for |
|---|---|
| H2 — cached update expires | No new valid update arrives for 300 ms, but the follower still uses the cached V2V acceleration. Radar remains usable in this case. |
| H3 — stale sample is accepted | A duplicate, reordered, delayed or prior-session sample gets past validation and affects a command. This can happen before the link timeout. |

Both can contribute to the H1 collision case in [PR #63](https://github.com/MayK-19/Team05-truck-platooning/pull/63) if they weaken or delay braking enough to exhaust the gap. A stale input affecting control is observable even if no contact occurs. A run can trigger both trees. Here the scope is `WirelessMsg`. If the simulated `RoadState` radar stream becomes unavailable, use S6 and the R12 SafeStop path.

## H2 — expired cached update

[Editable draw.io model](diagrams/fault_tree_h2.drawio)

![H2 fault tree](diagrams/fault_tree_h2.svg)

The AND gate requires an expired update stream and continued use of the cached input. The OR gate shows three ways the input can remain active.

| Event | Mitigation or expected behaviour | Check |
|---|---|---|
| H2.1 No valid update for 300 ms | With radar usable, B08 selects ACC at the R7 timeout and uses the larger gap without V2V acceleration. | In S3, block valid predecessor updates and log the time since the last accepted update, mode and V2V contribution to the command. |
| H2.2 Invalid input pushes the timer back | B02 refreshes the timer only on a valid new predecessor update. | In S5, send duplicates and wrong-sender updates during the S3 outage. Check that they do not postpone ACC. |
| H2.3 The timeout does not reach control in time | Check elapsed time in the controller's clock domain and use the updated mode in the control step. The prototype's three-cycle counter represents 300 ms only at the nominal period. | Delay a control release in simulation and compare the elapsed time at mode selection with the nominal timeout and the observed transition. |
| H2.4 The cached value remains enabled in ACC | B10 excludes predecessor acceleration when ACC is selected. | Hold radar readings and speed constant and vary the cached acceleration. In ACC the command should be unchanged. In S4, send a valid update from the predecessor and check that CACC resumes with radar still usable. |

## H3 — stale sample passes validation

[Editable draw.io model](diagrams/fault_tree_h3.drawio)

![H3 fault tree](diagrams/fault_tree_h3.svg)

The two necessary conditions are acceptance of a stale sample and subsequent use in a CACC command. A sample may be new to the receiver by sequence number and still carry an old measurement.

| Event | Mitigation or expected behaviour | Check |
|---|---|---|
| H3.1 Duplicate or out-of-order sample accepted | Apply R6: require the current predecessor and a sequence number newer than the last accepted for that sender. | In S5 send sequence 42, then 42 and 41. Confirm the new arrivals leave both accepted acceleration and timer unchanged. |
| H3.2 Delayed sample with a higher sequence number accepted | For #11 and #16, agree a bound on sample age and how the receiver will determine it. A generation timestamp would need comparable clocks or a defined clock-offset bound. This is a proposed design extension. | In an S5 variant, deliver sequence 43 with an older measurement after 42. Record sequence order and measurement age separately. Once an age policy is agreed, verify that an over-age sample neither changes the command input nor refreshes the timer. |
| H3.3 Prior-session sample accepted after a sender restarts | Agree how to identify a new sender session and reject data arriving from earlier sessions. Define how B02 resets when the predecessor changes. | In simulation, restart the sender and deliver a queued sample from the earlier session after the new session starts. Track which session supplied the accepted control input. |
| H3.4 The accepted sample reaches the control step | Use only the validated update from B02. Block V2V acceleration when in ACC and prioritise SafeStop if radar loss has been detected. | Log the ID, sequence and value consumed by B10 so receipt, acceptance and use can be checked separately. |

## Quantification and review

There are no measured probabilities yet. For each controlled fault scenario, log sender, sequence, generation time where available, receive time, acceptance, mode and the acceleration actually used by control. Count the number of runs satisfying each AND gate, divided by the number of runs under the stated test conditions. If a run meets both H2 and H3, keep that overlap when reporting their combined frequency. To estimate occurrence in a wider workload, the team would also need defensible distributions for delays, loss and restarts.

**Review with Prasad:** check the distinction between missed control cycles and elapsed time, and agree how to record timing in the fault runs. Confirm the freshness and session policy with the owners of #11 and #16 before treating the H3 proposals as requirements.
