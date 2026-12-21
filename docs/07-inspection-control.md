# Inspection record: follower control and state transitions

Issue #39 · Inspection owner: Danial Rafiee · Record reviewer: Devashish Despande

This inspection looks at Deepa Halapeti's distance-control design and truck state model. It checks where their behaviour agrees with the requirements and where a change or a decision is still needed. The earlier DDS code is a comparison point for the implementation.

| Source inspected | Scope |
|---|---|
| Deepa's [control design](https://github.com/MayK-19/Team05-truck-platooning/blob/5b73c3268a6fb434d376f3b748c3db373fdecba5/docs/agile/12-control-behaviour-design.md) and [truck state diagram](https://github.com/MayK-19/Team05-truck-platooning/blob/5b73c3268a6fb434d376f3b748c3db373fdecba5/docs/agile/Activity%20diagram.svg) | Main artifacts inspected. Checked normal control, timeout and recovery, radar loss and membership transitions. The diagram file is titled “Activity diagram,” while the model itself shows states and transitions. |
| [Requirements at PR #59](https://github.com/MayK-19/Team05-truck-platooning/blob/f45c3ee47327b360e957d238049be908d26852a4/docs/02-requirements.md) and [scenarios at PR #60](https://github.com/MayK-19/Team05-truck-platooning/blob/787c2512eaff183af46d725f073f3e11586f5730/docs/02-system-context.md) | Comparison criteria. The review covers the follower behaviour relevant to S1–S8. |
| [DDS prototype at a1b2e25](https://github.com/MayK-19/Team05-truck-platooning/tree/a1b2e259877fc73611acb4e28d8fb8c6e2b03042/src) | Source inspection of message filtering, timeout, radar proxy, SafeStop and command limits. |

## Inspection checklist

| Check | Result | Evidence |
|---|---|---|
| Can a reviewer trace a scenario to an observable outcome? | Yes, for the faults inspected | S3 logs mode and gap after the timeout, S5 checks the accepted input, and S6 logs SafeStop and standstill. |
| Is the target gap distinguished from the 3 m minimum? | Follow-up | R3 specifies the target. R4 specifies the minimum observed gap. The control document provides the target calculation. The team still needs trace evidence for the 3 m criterion. See I39-05. |
| Do inputs, units and command bounds match between model and source? | Yes, for the reviewed control calculation | The gap uses own speed. The CACC calculation adds predecessor acceleration. The design and prototype clamp the normal command to −6 through +2 m/s². |
| Do invalid routine messages leave the accepted input and freshness timer unchanged? | Partly demonstrated | The source filters by predecessor ID and increasing sequence number. The local function check shows older or repeated numbers cannot reset the cycle counter. State-model guards need to say what “new” means. See I39-02. |
| Is elapsed time the basis for the timeout, and are recovery guards explicit? | Follow-up | The diagram uses three missed messages and the prototype counts cycles. The return arrow says “New msg / V2V Restored.” See I39-02 and I39-03. |
| Does radar loss override mode recovery and command maximum braking until standstill? | Follow-up in the model | The control description and historical code have the intended priority. The diagram names the state differently and leaves completion implicit. See I39-04. |
| Does each join or leave keep membership unchanged until approval? | Conflict for leave | Join shows an acceptance and rejection path. Leave goes directly to Alone on the request. See I39-01. |
| Can the emergency notification be traced to an interface and test? | Follow-up | Deepa's design names an emergency topic. The historical IDL defines two routine topics. The recipient and delay checks are specified in S8 but need an implemented event. See I39-06. |

## Findings and proposed corrections

| ID | What the inspection found | Correction and recheck | Status |
|---|---|---|---|
| I39-01 · R8 / S7 | The state diagram goes from Following to Alone on `LeaveRequest`; R8 permits a membership change after leader acceptance. | In #9 and #22 pass through a pending leave decision. Keep membership while pending or rejected, and go to Alone only after acceptance. Recheck all three outcomes in S7. | Proposed; model owner to update |
| I39-02 · R6–R7 / S4–S5 | The ACC-to-CACC arrow says “New msg.” The label omits current predecessor, increasing sequence and radar availability. | In #9 require a valid newer update from the current predecessor and usable radar. During S4/S5 send a duplicate and a wrong-sender sample before a valid sample, and repeat with radar unavailable. | Proposed; model owner to update |
| I39-03 · R7 / S3 | The prototype uses [`link_update()`](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon.h#L62-L82) once per cycle. The counter alone does not measure the 300 ms elapsed interval. | In #16 and #21 log elapsed time from the last accepted sample on a monotonic clock and compare the selected mode under jitter with the R7 timeout. Make the model guard match the agreed implementation. | Proposed; timing evidence needed |
| I39-04 · R12 / S6 | The state diagram calls the radar-loss state SafePoint and draws an unlabelled exit to a final node. The design says SafeStop, braking until standstill. The [prototype](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon_dds.c#L156-L176) latches its stop flag on radar loss and gives braking priority over normal gap control. | In #9 use SafeStop, show the braking action and a standstill condition, and record the detection and restart policy with #17. Check S6 from CACC and ACC, and with a V2V update arriving after radar loss. | Proposed; detection and restart remain open |
| I39-05 · R3–R4 / S1–S2 | The target formula is consistent with the prototype. The historical constants use 0.8 s in CACC and 1.6 s in ACC, while Deepa's document leaves tuning open. Choosing a target does not establish that the measured gap always stays above the floor. | In #12 label the two values as initial test settings, record the accepted values when tuned, and report steady-state tracking and the minimum gap as separate checks. [PR #65](https://github.com/MayK-19/Team05-truck-platooning/pull/65) already separates these criteria in the proposed model. | Documented in proposed model; test results pending |
| I39-06 · R14 / S8 | Section 7.3 names an emergency topic, but the [prototype IDL](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon_msgs.idl) only defines `WirelessMsg` and `RoadState`. | In #23 agree the emergency event and its timing criterion. In S8 log one leader trigger and receipt at each follower. Track missed delivery separately from a late receipt. | Pending #23 |

## Local function check

A small local C probe compiled the historical `platoon.h` with warnings enabled. It confirmed that a newer sequence resets the counter, duplicate and earlier sequences do not refresh it, three calls without a newer sequence clear the connected flag, and the next valid sequence restores it. It also checked that ACC ignores the cached V2V acceleration and that two extreme normal requests saturate at the configured bounds.

The probe checked the shared functions directly. DDS delivery, the 300 ms elapsed deadline, radar failure and vehicle trajectories still need scenario evidence. Keep this table as the inspection record and add the correction PR and the recheck result to each finding when the owner addresses it.
