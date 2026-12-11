# Phase 2 – Requirements and system analysis

Values are first proposals and can change after the design (Phase 4) and the tests (Phase 7).

## System boundary

Our system is **one follower truck with its controller**. Everything else is outside. (Daniel's analysis diagrams in [diagrams/task1_analysis_review.md](diagrams/task1_analysis_review.md) refine this boundary.)

| Inside the system | Outside the system (environment) |
|---|---|
| Controller (decides acceleration) | Driver of the leader truck |
| Interface to radar, speed sensor, radio | Truck in front (sends messages, is measured by the radar) |
| Motor and brake commands | Road |
| Connection monitor (are messages still coming?) | Wireless network |

The block diagram is in [03-architecture-behaviour.md](03-architecture-behaviour.md).

## Actors

| Actor | Role | Interacts with the system by |
|---|---|---|
| Driver (leader truck) | Drives the leader, can brake hard | Steering, pedals of the leader |
| Follower truck | Follows the truck in front automatically | The system itself |
| Truck in front | The leader or another follower | Messages and radar reflection |
| Road | Physical environment | Speed and distance change |

## Use cases

![Use cases](diagrams/use_cases.svg)

| Use case | Actor | Short description | Requirements |
|---|---|---|---|
| Drive the platoon | Driver | The leader drives; followers follow | R1, R2 |
| Follow front truck | Follower | Keep the distance with radar and messages | R3, R4, R5, R6, R7, R9 |
| Emergency brake | Driver | The leader brakes hard; the followers are told at once | R14 |
| Join platoon | Follower | A new truck asks the leader and drives up behind the last truck | R8 |
| Leave platoon | Follower | A truck says it leaves | R8 |

## Operating scenarios

| ID | Scenario | Expected behaviour | Requirements |
|---|---|---|---|
| S1 | Normal driving at constant speed | Followers keep 5 m + 0.8 s × speed | R3, R4, R5 |
| S2 | Leader brakes moderately | Followers brake in time, gap stays above 3 m | R4, R9 |
| S3 | Wireless messages are lost for a while | After 300 ms the follower uses radar only, with a bigger gap | R7 |
| S4 | Messages come back | The follower returns to normal mode with the next new message | R6, R7 |
| S5 | Old or repeated message arrives | It is ignored | R6 |
| S6 | Radar fails | The follower stops safely | R12 |
| S7 | A truck joins or leaves | The platoon is updated after the leader agrees | R8 |
| S8 | Leader brakes with full force | Emergency message reaches all followers quickly | R14 |
| S9 | Platoon of 5 trucks brakes | The distance error does not grow from truck to truck | R13 |

## Requirements

"Shall" requirements. **Verification** says how we will check it later (Phase 7). **Design in** says where the design decision is written (Phase 4, see [04-technical-design.md](04-technical-design.md)).

| ID | The system shall ... | Verification | Design in | Priority |
|---|---|---|---|---|
| R1 | have a leader driven by a person and followers that drive automatically | Demo | §3 Control | High |
| R2 | work with 2 to 5 trucks | Test | §2 Communication | High |
| R3 | keep a distance of 5 m + time gap × speed (time gap 0.8 s with messages) | Test | §3 Control | High |
| R4 | never let the distance go below 3 m | Test, simulation | §3 Control | High |
| R5 | send a message from each truck every 100 ms | Timing test | §2, §5 Timing | High |
| R6 | ignore old or repeated messages (message number) | Test | §2 Communication | High |
| R7 | use only the radar with time gap 1.6 s if no new message arrives for 300 ms | Test | §2, §5 Timing | High |
| R8 | let a truck join or leave after asking the leader | Test | §2 Communication | Medium |
| R9 | limit acceleration to between -6 and +2 m/s² | Test | §3 Control | High |
| R10 | have no data races, and a monitor shall see data from one moment | ThreadSanitizer, review | §4 Concurrency | High |
| R11 | give the same result with one or many OpenMP threads | Compare output | §4 Concurrency | Medium |
| R12 | stop a follower safely if its radar fails | Fault tree, test | §3 Control | High |
| R13 | not let the distance error grow from truck to truck (string stability) | Simulation | §3 Control | High |
| R14 | tell all trucks quickly when emergency braking starts | Timing test | §2 Communication | Medium |

**Non-functional (all):** the control step must finish inside its 100 ms period (checked in Phase 6).

## Safety hazards to analyse (input for Phase 7)

| ID | Hazard | Possible causes |
|---|---|---|
| H1 | A follower hits the truck in front | Radar fails, brakes too weak, controller wrong |
| H2 | A follower trusts old messages | Timeout not detected |
| H3 | A follower trusts old data from the communication layer | No age check on received data |

## Traceability

Every requirement has a verification method (this page) and a design place (Phase 4). Later phases add the code (Phase 5) and the test result (Phase 7).
