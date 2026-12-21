# H1 fault tree: follower strikes the preceding truck

This analysis for Issue #36 covers the case where a follower and the truck immediately ahead are in the same lane during a braking demand. The point-vehicle simulation represents contact when their gap reaches zero. The 3 m minimum in R4 is a separate acceptance threshold: a run can fail R4 before reaching the top event.

The model follows [R4 and R12 in PR #59](https://github.com/MayK-19/Team05-truck-platooning/pull/59), [the scenarios in PR #60](https://github.com/MayK-19/Team05-truck-platooning/pull/60) and [the controller blocks in PR #61](https://github.com/MayK-19/Team05-truck-platooning/pull/61). It is scoped to the straight-road simulation and the fault conditions below.

[Editable draw.io model](diagrams/fault_tree_h1.drawio)

![H1 fault tree showing gap, command and brake-response branches](diagrams/fault_tree_h1.svg)

## Events and mitigations

The OR gates group alternative ways of reaching H1. A fault such as loss of radar counts toward H1 only when the resulting delay uses up the braking margin. The same run can have more than one contributing event.

| Event | When it contributes to H1 | Design or implementation measure | Simulation check |
|---|---|---|---|
| E1 Starting gap too short | The starting gap is insufficient for the approach speed and braking demand even with a timely command. | Use B09 to set the target gap. Validate the starting gaps and speed range against braking scenarios before accepting the configuration. | In S2, vary the initial gap and record minimum gap and contact separately. |
| E2 Predecessor braking exceeds the available follower response | Under the tested braking demand, even a timely maximum follower response cannot avoid contact from the initial state. | Document the braking assumptions used for both vehicles. Compare those assumptions with the limit in R9 when selecting the gap settings. | In S2 and S8, vary the predecessor braking profile and record minimum gap. S8 delivery timing is checked separately. |
| E3 Radar-loss handling is too late | The radar fails and SafeStop begins after the available braking margin is exhausted. | B07 and B08 give SafeStop priority on detected radar loss. Agree a detection bound and prevent old radar values from continuing to feed gap control after detection. | In S6, inject radar loss in CACC and ACC. Log fault time, detection, brake command and standstill. |
| E4 Invalid V2V data affects the command | Old, repeated or wrong-sender acceleration is accepted and leads to insufficient braking. | B02 validates sender and sequence. Invalid samples leave the accepted acceleration and freshness timer unchanged. With usable radar, B08 switches to ACC after the R7 timeout and excludes V2V acceleration. | In S5, inject invalid messages; use S3 to check the timeout and radar-only command. |
| E5 A valid brake command is applied too late | The controller commands timely braking but the vehicle applies it after the braking margin is exhausted. | Record separate timestamps for command release and simulated application. Include the delay in the timing and braking evaluation. | In a simulation fault run based on S2, vary the command-to-application delay and log both timestamps. |
| E6 The vehicle responds with less braking than requested | The applied response is weaker than the requested and allowed deceleration, and the remaining gap closes. | Compare the bounded command from B11 with the simulated vehicle response. Include reduced braking in the fault evaluation. | In a simulation variant of S2 or S6, log commanded and applied acceleration alongside the gap. |

## Probability estimate

Use the braking scenario and the tested exposure (one run of one following pair) when reporting probabilities. For each run, record the scenario inputs, H1 outcome and any contributing events. With representative runs, estimate the conditional probability of H1 as the number of runs with contact divided by the total number of runs in that scenario. If event-level results are available, count the union of the event flags so a run with several causes is counted once. Do not treat a shared loss of V2V and simulated radar as independent: the prototype may supply both streams from the preceding process.

| Estimate | Data needed | Current status |
|---|---|---|
| Probability of each contributing event per scenario run | Number of runs that meet the event condition, plus total runs | Pending fault runs |
| Probability of H1 in each scenario | Number of runs where the simulated gap reaches zero, plus total runs | Pending fault runs |

Artificial fault sweeps show which conditions lead to contact. Their observed fractions depend on the input distribution, so report how faults were sampled before interpreting a fraction as an occurrence probability. No probability values are assigned in this draft.
