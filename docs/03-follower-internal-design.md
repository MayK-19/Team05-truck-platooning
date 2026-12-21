# Phase 3 – Follower internal design and constraints

Issue #38 refines the controller architecture in [PR #61](https://github.com/MayK-19/Team05-truck-platooning/pull/61). The constraint values and mode changes follow [the requirements in PR #59](https://github.com/MayK-19/Team05-truck-platooning/pull/59) and [the scenarios in PR #60](https://github.com/MayK-19/Team05-truck-platooning/pull/60). This view uses T3 as the follower and T2 as its predecessor. Membership, outgoing updates and leader emergency messages remain in the architecture context.

## Internal block diagram

[Editable draw.io file](diagrams/ibd_follower.drawio)

![Internal block diagram of the follower](diagrams/ibd_follower.svg)

The boundary ports carry routine V2V data, radar data, own speed and the commanded acceleration. Inside, the names before the colons identify parts and the names after the colons identify their types. The connectors identify the data or event passed between them. The budget and ownership of tasks remain in the timing design.

| Design part | Refines | What it does |
|---|---|---|
| D01 `sender : SenderFilter` | B02 Message Monitor | Passes a routine sample only when its sender matches the current predecessor. |
| D02 `seq : SequenceGate` | B02 Message Monitor | Accepts a newer sequence and sends the accepted input to control and to the freshness timer. Ignored samples change neither. Session and predecessor-change rules are open in #16. |
| D03 `timer : FreshnessTimer` | B02 Message Monitor | Signals fresh data or an expired link. R7 sets the timeout at 300 ms without a valid update. The design has to account for timing jitter when implementing the timeout. |
| D04 `detector : RadarLossDetector` | B07 Safety Supervisor | Supplies the detected radar-loss event. B08 then selects SafeStop even if V2V is still arriving. The detection bound and restart rule are open in #9 and #17. |
| D05 `sat : Saturator` | B11 Command Limiter | Constrains the requested acceleration before forwarding it to the simulated vehicle. |

**Read the flow.** In CACC, B10 receives valid predecessor acceleration in addition to radar and own speed. In S3, if radar stays usable and valid V2V updates stop for 300 ms, B08 selects ACC. B09 switches to the larger time gap and B10 excludes the V2V contribution. In S6, B08 selects SafeStop on detected radar loss. B10 then requests maximum configured braking until standstill and D05 applies the actuator command bounds. S4 exercises recovery from ACC while radar is still usable.

## Parametric diagram

[Editable draw.io file](diagrams/parametric_follower.drawio)

![Parametric diagram of follower gap and command constraints](diagrams/parametric_follower.svg)

Repeated value names identify the same property of the follower model. Each solid binding equates a value property and the corresponding constraint parameter. The gap calculation is for the point-vehicle simulation.

| Constraint | Values and units | How to check it |
|---|---|---|
| Target gap (R3) | `gTarget = d₀ + T × vOwn`. Use `d₀ = 5 m`, `vOwn` in m/s and `T` in seconds. | In S1 check the target calculation at more than one speed. |
| Simulated measured gap (R3, R4) | `g = xFront − xOwn`. Positions and gap are longitudinal, in metres. | In S1 and S2 compare the gap reported through the radar interface with the simulated positions. |
| Gap error (R3) | `e = g − gTarget` in metres. | Log error after settling in S1. Score it when the tracking tolerance and settling window are agreed. |
| Minimum gap (R4) | `g ≥ 3 m` for every adjacent pair throughout each specified driving run. | Record the minimum over the sampled trace and flag any value below 3 m. The constraint states the acceptance criterion. Time resolution and the test conditions limit what a sampled run demonstrates. |
| Acceleration bounds (R9) | `−6 m/s² ≤ aCmd ≤ +2 m/s²`. This is the command passed to the simulated vehicle. | In S2 and S6 record the bounded command, including the SafeStop request. |
| Mode time gap (R3, R7) | Use `T_CACC` in CACC and `T_ACC` in ACC, with `T_ACC > T_CACC`. The time-gap policy applies to the two following modes. | In S3 and S4 check that B09 selects the configured gap for the new mode. |

The initial timing-gap settings from the previous draft are `T_CACC = 0.8 s` and `T_ACC = 1.6 s`, subject to tuning in #12. For a calculation example at 20 m/s the target gaps are 21 m and 37 m, respectively. These targets are different from the 3 m minimum and are not measured test results.

**Review with Deepa:** confirm the gap and mode bindings against #9 and #12, then agree the timing and tuning parameters to use in the scenario checks. The architecture and its links are under review in PR #61. This section can be linked from the architecture once both changes land.
