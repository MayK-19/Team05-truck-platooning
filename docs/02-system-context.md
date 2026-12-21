# System boundary, use cases and operating scenarios

This analysis follows one truck's onboard platooning controller. In the four-truck example, T1 is the human-driven leader and T2, T3 and T4 follow. Take the controller on T3 as the subject: T2 supplies its routine driving updates, T4 uses the updates it publishes, and T1 decides membership and initiates leader emergency notifications. The same controller model applies to T2, whose predecessor is also the leader, and T4, which has no following truck.

The requirement IDs refer to the [Issue 6 requirements submitted for review](https://github.com/MayK-19/Team05-truck-platooning/blob/f45c3ee/docs/02-requirements.md). The scenarios below describe expected behaviour for the simulation.

## System boundary

| Inside the follower controller | Outside the controller | What crosses the boundary |
|---|---|---|
| Sensor interfaces and distance controller | Simulated radar, own-speed sensor and vehicle dynamics | Measured gap, predecessor speed and own speed enter. The controller sends a longitudinal acceleration or braking command to the vehicle. |
| Message validation, freshness timer and mode selection | Preceding truck and wireless channel | Routine updates carry sender ID, sequence number and acceleration. An absent, duplicate or wrong-sender update cannot refresh the timer. |
| Periodic update publisher | Following truck, when present | The subject publishes its own ID, sequence number and acceleration each cycle. |
| Follower-side membership and emergency handling | Leader truck | Join/leave requests go to the leader. Membership decisions and emergency notifications reach the follower. |

The participating vehicle actors are the **leader**, **immediate predecessor** and **following truck**. The leader's driver supplies input to the leader and affects the follower indirectly. The road, sensors, actuators and simulated channel form the operating environment. Steering and the leader's own membership decision logic are outside this controller.

## Use cases

![Vehicle actors and follower use cases](diagrams/use_cases.svg)

| Use case | Interaction and observable outcome | Requirements |
|---|---|---|
| Follow preceding truck | Use radar and valid predecessor updates to control the gap. If messages expire, continue on radar with a larger target gap. If radar loss is detected, brake to standstill. | R1, R3, R4, R6, R7, R9, R12 |
| Share driving update | Publish one update per control cycle so the next truck can use this follower as its predecessor. The last truck still publishes. | R5 |
| Join platoon | The joining truck requests admission. It becomes a member only after the leader accepts. | R8 |
| Leave platoon | The member requests departure. Membership stays unchanged while the request is pending or rejected; it changes on acceptance. | R8 |
| Receive emergency notification | When the leader starts emergency braking, each follower must receive the event. The response and maximum delay are open in #6. | R14 |

## Operating scenarios

Use four trucks unless a case states otherwise. Across driving runs, record the minimum adjacent gap (R4, at least 3 m) and the follower commands (R9, −6 to +2 m/s²). These are acceptance criteria to check against traces.

| ID | Starting condition and event | Expected observation | Requirements |
|---|---|---|---|
| S1 | The leader holds a steady speed; radar and routine messages are available. | Each follower tracks its own predecessor with target gap 5 m + T × own speed. Record the settled gap error, one publication per 100 ms cycle and each control step's completion time. Repeat with 2, 3, 4 and 5 trucks for R2. | R1–R5 |
| S2 | The leader brakes moderately during steady following. | Followers adjust their commands in response to their respective predecessors. Check the 3 m gap floor for every pair and the command limits throughout braking. | R1, R4, R9 |
| S3 | T3 is following T2 in CACC. Suppress T2's routine updates to T3 while radar stays usable. | After 300 ms without a new valid update, T3 enters ACC, drops the V2V acceleration input and uses the larger time gap. Measure elapsed time from the last accepted update. | R6, R7 |
| S4 | T3 is in ACC after S3. Restore a valid newer update from T2 with radar still usable. | On that update T3 resumes CACC and uses the cooperative time gap. If radar has failed, use S6. | R6, R7, R12 |
| S5 | After a valid update from T2, deliver a duplicate, an older sequence number and a routine update from T1 to T3. | None changes T3's accepted acceleration or resets its timer. A newer sequence number from T2 is accepted. | R6 |
| S6 | Remove T3's radar input during CACC and, in a separate run, during ACC. | Once radar loss is detected, T3 enters SafeStop, discards the last radar value for control and commands maximum braking until stationary. Repeat with V2V available and lost. | R9, R12 |
| S7 | A fourth truck requests to join a three-truck platoon. Separately, a member of a four-truck platoon requests to leave. | For each operation, compare membership before and after the leader's reply. A pending or rejected request preserves membership. Acceptance changes the count from 3 to 4 or from 4 to 3 respectively. | R2, R8 |
| S8 | The driver initiates emergency braking at T1 with three followers present. | Record the trigger and receipt at T2, T3 and T4. Any missing receipt fails the delivery check. Report the longest delay; scoring its timeliness needs an agreed deadline. | R1, R14 |
| S9 | Five trucks start in steady following and the leader brakes. | Over the same braking and recovery window, calculate each follower's peak absolute difference between measured and target gaps. Each peak must be no larger than the one immediately ahead, starting with the second follower. | R2, R3, R4, R13 |

R10 and R11 concern the simulation implementation. Their checks use shared-state snapshots and comparisons between OpenMP runs, respectively. Neither needs a vehicle actor or a new driving scenario.

**For review with Deepa:** S3 and S6 have different triggers and outcomes. S7 uses leader acceptance for both operations, including leave. Check those transitions against the state machine in #9. Timing for radar-loss detection, restart after standstill, tuned time gaps and the emergency response remain open as recorded in #6.
