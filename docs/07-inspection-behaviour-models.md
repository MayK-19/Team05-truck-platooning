# Inspection record: behaviour models (signals, events, messages)

Issue #70 · Inspector: Mayuresh Kumbhar · Record reviewers: Devashish Despande, Deepa Halapeti

This is an ESE Task 4 inspection of other members' models. It answers two points of the lecturers' review: check the state machines, in particular their signals and message events, and check the communication protocol. The record lists findings and proposed corrections only. No inspected diagram is changed here. Each owner decides how to apply the findings in their own issue.

> Drafted with AI assistance (Claude) from the rendered diagrams and their draw.io sources. The inspector verifies every finding before this record is merged.

## 1. Inspected artefacts

| ID | Artefact | Source (branch or PR, commit) | Owner issue |
|---|---|---|---|
| A1 | Truck state machine `state_machine.drawio` | `test` @ `fc623d1` | #9 |
| A2 | Truck states, file `docs/agile/Activity diagram.drawio` | `Deepa_H` @ `5b73c32` | #9 |
| A3 | Sequence: normal following `sequence_normal.drawio` | PR #69 @ `1283a46` | #10 |
| A4 | Sequence: lost, stale and restored messages `sequence_lost.drawio` | PR #69 @ `1283a46` | #10 |
| A5 | Sequence: joining `sequence_join.drawio` | PR #69 @ `1283a46` | #10 |
| A6 | Activity: follow one cycle `activity_follow.drawio` | `test` @ `fc623d1` | #9 |
| A7 | Activity: join `activity_join.drawio` | `test` @ `fc623d1` | #9 |
| A8 | Activity: emergency braking, follower response `activity_emergency.drawio` | `test` @ `fc623d1` | #9 |
| A9 | Message definitions `platoon_msgs.idl` (`WirelessMsg`, `RoadState`) | commit `a1b2e25` | #11 |

## 2. Inspection criteria and course references

| Check | What is expected | Course reference |
|---|---|---|
| C1 | State machine transitions carry an event (trigger), an optional guard and an optional effect; states may have entry, exit and do behaviour | ESE_4 Analysis & Design 02, slide 25 (State Machine Diagram) |
| C2 | State machines are built by identifying the external events first, then attaching transitions to them, then adding internal actions | ITESD Design UML, state machine modelling process, steps 1 to 4 (20.10.25) |
| C3 | Each lifeline of a sequence diagram is refined into a state machine; received messages become triggers, sent messages become effects | MESUML exercise 4 (refine the sequence diagram into a state machine per class) |
| C4 | A sequence diagram specifies interactions as message flows; a message combines control and data flow; diagrams sit in a frame with lifelines and execution specifications | ESE_4 Analysis & Design 02, slides 14 and 15 |
| C5 | Activity diagrams show the reception and sending of signals with AcceptEventAction and SendSignal actions, start with an initial node and end with a final node | ESE_4 Analysis & Design 02, slide 9 (Basic Actions) |
| C6 | Data exchanged between blocks is typed and shown as flow properties on ports and as item flows on connectors | ESE_4 Analysis & Design, slides 30 to 33 (Ports, Flow Property, Item flow) |
| C7 | Message names and parameters are the same in every diagram and in the message definition (IDL) | Consistency check, ESE Task 2 (state machines must fulfil the interaction behaviour) |

## 3. Positive points

- The degradation chain CACC → ACC → SafeStop is the same in A1, A2, A6 and A8 and matches requirements R7 and R12.
- A2 uses a composite `Following` state with CACC and ACC as substates. This is the right structure for "radar fails" leaving from either substate.
- A2 names the join outcome as signals (`JoinRequest`, `LeaderAccepted`, `LeaderRejected`, `LeaveRequest`) instead of prose.
- A4 covers all four message faults the stakeholder brief asks about: lost, duplicated, out-of-order, and restored. Each case names the rule used (`seq <= lastSeq`).
- A3 to A5 use `loop` and `alt` combined fragments with guards, and separate the communication check, sensors, controller and actuators as lifelines.
- A8 uses proper initial and final nodes, bracketed guards and merge nodes, and states clearly which parts are planned.

## 4. Findings

Severity: **Major** = the diagram does not show the signal, event or data the review asked for, or contradicts a requirement. **Minor** = notation or naming.

### 4.1 State machines (A1, A2)

| ID | Artefact | Finding (evidence) | Criterion | Proposed correction | Severity | Owner |
|---|---|---|---|---|---|---|
| F01 | A1 | Triggers are prose, not events: "leader says yes", "leader says no", "radar fails", "new message arrives". | C1, C2 | Use signal events named after protocol messages, for example `JoinAnswer(accepted)`, `JoinAnswer(rejected)`, `WirelessMsg(seq)`, and an internal signal `RadarLost` from the radar-loss detector. | Major | #9 |
| F02 | A1, A2 | The 300 ms rule is written as text ("no new message for 300 ms", "No New / 3 missed V2V messages"). It is a time event. | C1 | Model it as `after(300 ms)` measured from the last accepted `WirelessMsg`, and reset the timer as the effect of each accepted message. | Major | #9 |
| F03 | A1, A2 | No guards. Requirement R6 says only a newer message from the predecessor counts. | C1, C7 | Guard the CACC-entry transition: `WirelessMsg(seq) [sender = predecessor and seq > lastSeq]`. | Major | #9 |
| F04 | A1, A2 | No effects on any transition, so the messages the truck sends are invisible: the join request, the leave request and the periodic own update. | C1, C3 | Add effects, for example `/ send JoinRequest(truckId)` on Alone → Joining and `/ send LeaveRequest(truckId)` on leaving. Show the periodic `WirelessMsg` and `RoadState` publish as a do behaviour or an internal transition of `Following`. | Major | #9 |
| F05 | A1, A2 | SafeStop has no entry or do behaviour and is followed directly by a final state, so there is no restart rule. | C1 | Add `entry / aCmd := MAX_BRAKE` and `do / brake until v = 0`; decide the exit or restart rule (open point P2). | Major | #9 |
| F06 | A2 | "No New / 3 missed V2V messgaes": the slash separates trigger from effect in UML, so this label reads as trigger "No New" with effect "3 missed V2V messages". Spelling error in "messgaes". | C1 | Replace with the time event from F02. | Minor | #9 |
| F07 | A2 | `LeaveRequest` goes directly from `Following` to `Alone`. R8 requires leader acceptance before membership changes. | C7 (R8) | Add a `Leaving` state: `LeaveRequest` sent as effect, `LeaveAck` as trigger back to `Alone`. | Major | #9 |
| F08 | A1, A2 | No transition for an emergency message (R14), although A8 and the use cases include it. | C3, C7 (R14) | Add `EmergencyBrake` as a trigger from `Following` once the message is defined (open point P3). | Major | #9, #23 |
| F09 | A1 vs A2 | The same state is called `SafeStop` in A1, the control design and the requirements, and `SafePoint` in A2. | C7 | Use `SafeStop` everywhere. | Minor | #9 |
| F10 | A2 | The file is named `Activity diagram` but contains a state machine, and sits in `docs/agile/`. | Repository rules | Rename to `docs/diagrams/state_machine_truck.drawio` with its `.svg`. | Minor | #9 |
| F11 | A1, A2 | Communication state (link fresh or expired) and control mode (CACC, ACC, SafeStop) are mixed in one machine. ESE Task 2 asks for state machines of at least three components. | C3 | Consider separate state machines for the message monitor (link fresh, expired), the mode manager (CACC, ACC, SafeStop) and membership (Alone, Joining, Member, Leaving). This is a team decision (P1). | Major | #9 |
| F12 | A1, A2 | No `stm` frame naming the owning block. | C1 | Frame each diagram as `stm [block] <BlockName>`, using the block names of the BDD in PR #61. | Minor | #9 |

### 4.2 Sequence diagrams (A3 to A5)

| ID | Artefact | Finding (evidence) | Criterion | Proposed correction | Severity | Owner |
|---|---|---|---|---|---|---|
| F13 | A3 to A5 | All messages use a filled arrowhead (draw.io `endArrow=classic`). DDS writes and deliveries are asynchronous signals. | C4 | Use the asynchronous message notation (open arrowhead) for `publish`, `deliver`, `JoinRequest` and `JoinAnswer`. | Minor | #10 |
| F14 | A3 to A5 | `deliver(...)` messages are dashed. A dashed line denotes a reply to a synchronous call, but a delivery is a new message from the middleware. | C4 | Draw deliveries as solid asynchronous messages. Keep dashed lines only for real replies, for example `gap_m, relSpeed, v_own` returned by `readRadarAndOwnSpeed()`. | Minor | #10 |
| F15 | A4 | The lost message is a dashed line with no arrowhead plus an "X", labelled `[LOST]`. Square brackets read as a guard. | C4 | Use the UML lost-message notation (a message ending in a filled circle) and drop `[LOST]` from the label. | Minor | #10 |
| F16 | A4 | The 300 ms timeout is a note. | C4 | Add a duration constraint `{0..300 ms}` between the last accepted message and the switch to ACC, so the timing requirement R7 is part of the interaction. | Major | #10 |
| F17 | A3 | `telemetry(speed, accel, roadState)` does not match the message definitions: `WirelessMsg` carries `truck_id, seq, accel`; speed and position are in `RoadState`. | C7 | Use the IDL names and fields, for example `WirelessMsg(truck_id, seq, accel)` and `RoadState(truck_id, position, speed)`, or update the IDL first in #11. | Major | #10, #11 |
| F18 | A3, A4 | Radar data appears twice: `RoadState` is delivered over DDS, and the follower also calls `readRadarAndOwnSpeed()` on a `Radar / Sensors` lifeline. In the prototype, `RoadState` is the simulated radar. | C7 | State in the diagram which one is the radar source in the simulation, and show the other as the real-vehicle equivalent in a note. | Major | #10 |
| F19 | A5 | `JoinAnswer(ACCEPT, rearSlot)` and `JoinAnswer(REJECT, reason)` use fields that no message definition contains. | C7 | Define `JoinRequest` and `JoinAnswer` with their fields in the protocol (#11), then use the same names here. | Major | #10, #11 |
| F20 | A5 | No timeout or retry for a lost `JoinAnswer`; the Milestone 1 report had bounded retries. The other members are not told about the new member. | C4, C7 (R8) | Add an `opt` or `alt` fragment for the timeout with a retry limit, and a membership update from the leader to the platoon. | Major | #10 |
| F21 | A3 to A5 | Self-messages contain statements and formulas, for example `gap = 5m + 0.8s*v_own; boundCmd()` and `timeout_300ms -> switchToRadarACC()`. | C4 | Use operation names (`computeCommand()`, `switchMode(ACC)`) and move formulas to notes or to the parametric diagram. | Minor | #10 |
| F22 | A3 to A5 | Titles are free text ("Phase 3 Sequence Diagram 1 ..."), and the files carry "Branch: test" although they are on `devashish/10-Sequence-diagrams`. | C4 | Use `sd <name>` frames and drop the stale branch label. | Minor | #10 |
| F23 | A3 to A5 | The diagrams are in `Phase 3 Sequence diagrams/` outside `docs/`, and the `.drawio` and `.svg` names differ. `tools/check_docs.py` only checks pairs under `docs/`, so CI does not see them. | Repository rules | Move them to `docs/diagrams/sequence_<name>.drawio` with a same-named `.svg`. | Minor | #10 |
| F24 | — | No sequence diagram exists for emergency braking (R14), leave (R8) or radar loss to SafeStop (R12). | ESE Task 1 | Add them once the messages are defined. | Major | #10 |

### 4.3 Activity diagrams (A6 to A8)

| ID | Artefact | Finding (evidence) | Criterion | Proposed correction | Severity | Owner |
|---|---|---|---|---|---|---|
| F25 | A6, A7 | Drawn as flowcharts: ellipses for start and end, unbracketed guards ("yes", "no"). | C5 | Use initial and final nodes and bracketed guards `[yes]`, as A8 already does. | Minor | #9 |
| F26 | A6, A8 | Receiving `WirelessMsg` and `RoadState` and publishing them are ordinary actions. | C5 | Use AcceptEventAction for each received message and SendSignal for each publish. | Major | #9 |
| F27 | A7 | The decision "Fewer than 5 trucks?" is the leader's, but it sits in the joining truck's flow. No reception of `JoinAnswer` and no timeout. | C5, C7 (R8) | Use activity partitions for joining truck and leader; send `JoinRequest`, accept `JoinAnswer`, and add a timeout branch. | Major | #9 |
| F28 | A6 | Code statements as actions (`missed = 0`, `missed = missed + 1`). | C5 | Name actions by intent ("Reset message timer") and keep the counter in a note or a pin. | Minor | #9 |
| F29 | A6 | Data used by the control step (gap, speeds, accepted acceleration) is not shown. | C5, C6 | Add object flows or pins for the exchanged data. | Minor | #9 |

### 4.4 Message definition and protocol (A9)

| ID | Artefact | Finding (evidence) | Criterion | Proposed correction | Severity | Owner |
|---|---|---|---|---|---|---|
| F30 | A9 | The IDL defines only `WirelessMsg` and `RoadState`. The diagrams use `JoinRequest`, `JoinAnswer`, `LeaveRequest`, `LeaveAck` and `EmergencyBrake`, which have no definition. | C6, C7 | One message and signal catalogue in the protocol document: name, sender, receiver, fields with units, period or trigger, QoS, and the reaction to loss. Every diagram uses these names. | Major | #11 |
| F31 | A9 | Neither message carries a timestamp, so a receiver cannot judge the age of data. The design notes already list this as open. | C7 (R6, R7) | Decide whether to add a sender timestamp (open point P4). | Major | #11 |

## 5. Summary

| Group | Major | Minor | Total |
|---|---|---|---|
| State machines (F01–F12) | 8 | 4 | 12 |
| Sequence diagrams (F13–F24) | 6 | 6 | 12 |
| Activity diagrams (F25–F29) | 2 | 3 | 5 |
| Message definition (F30–F31) | 2 | 0 | 2 |
| **Total** | **18** | **13** | **31** |

The common cause of most major findings is F30: there is no single definition of the messages and signals, so each diagram names the exchanged data in its own words. Defining the catalogue first (in #11) and then updating the diagrams from it would resolve F01, F03, F04, F08, F17, F19 and F27 together.

## 6. Open points for the team (not decided here)

| ID | Question | Affects |
|---|---|---|
| P1 | Which components get their own state machine (message monitor, mode manager, membership, leader)? | F11, ESE Task 2 |
| P2 | What ends SafeStop: standstill only, or a restart after radar recovery? | F05 |
| P3 | Who may send `EmergencyBrake`, to whom, and with which deadline (R14)? | F08, F24 |
| P4 | Does `WirelessMsg` get a sender timestamp? | F31 |
| P5 | Does the follower return to CACC on the first valid message or after N consecutive ones? | F01, F16 |

## 7. Follow-up

Each owner answers the findings in their issue (#9, #10, #11): accepted and fixed, accepted later, or rejected with a reason. The inspector re-checks the corrected diagrams and updates this record.
