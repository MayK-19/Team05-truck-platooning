# Phase 3 – Follower architecture

Issue #8 uses the controller boundary in [the Issue #7 analysis](https://github.com/MayK-19/Team05-truck-platooning/blob/787c2512eaff183af46d725f073f3e11586f5730/docs/02-system-context.md) and the requirements in [the Issue #6 review](https://github.com/MayK-19/Team05-truck-platooning/blob/f45c3ee47327b360e957d238049be908d26852a4/docs/02-requirements.md). The three figures refine the context, blocks and analysis decomposition on the `test` branch. For edits, open the matching `.drawio` file and update the `.svg` preview when the diagram changes.

| View | What it shows | Editable source |
|---|---|---|
| Follower context | What crosses the controller boundary in a four-truck platoon | [context_onboard.drawio](diagrams/context_onboard.drawio) |
| Longitudinal control overview | How measurements and accepted updates reach control, and how the command reaches the vehicle | [blocks.drawio](diagrams/blocks.drawio) |
| Analysis block definition | The 12 responsibilities owned by one follower controller | [blocks_analysis.drawio](diagrams/blocks_analysis.drawio) |

## Follower context

![Follower context](diagrams/context_onboard.svg)

The reference controller is on T3. It reads T2's routine acceleration updates and publishes its own update for T4. T1 handles admission and departure decisions and initiates emergency notifications. Following the same roles, T2 uses T1 as its predecessor and T4 still publishes when there is no truck behind it. The simulation also needs to run with two to five trucks (R2).

Radar measurements, the own-speed sensor and vehicle dynamics are outside the controller. The sensing and V2V inputs have separate roles. A simulation may derive both from the same truck process, so S3 and S6 need separate fault inputs to exercise communication loss with usable radar and radar loss with or without V2V. The context shows logical message destinations. Topic names, delivery route and QoS belong to #11 and the interaction diagrams in #10.

## Control overview

![Longitudinal control overview](diagrams/blocks.svg)

The controller calculates a target gap from its own speed and the configured time gap. It sends a bounded command to the vehicle model. That command is checked for R9. The 3 m gap in R4 and the five-truck stability target in R13 are assessed from whole-run traces.

## Analysis block definition

![Follower controller block definition](diagrams/blocks_analysis.svg)

The filled diamond connects the whole controller to each owned part. The blocks identify responsibilities for the analysis. Several may be realised in one module.

| Block | Responsibility | Requirements | Scenarios |
|---|---|---|---|
| B01 V2V interface | Receive and send messages across the controller boundary | R5, R8, R14 | S1, S3, S7, S8 |
| B02 Predecessor message monitor | Accept routine data from the current predecessor with a newer sequence number. Only acceptance refreshes the timer. | R6, R7 | S3–S5 |
| B03 Driving update publisher | Publish own ID, sequence and acceleration once per 100 ms cycle. The control step has the same 100 ms deadline. | R5 | S1 |
| B04 Membership manager | Keep membership unchanged until the leader accepts the join or leave request | R8 | S7 |
| B05 Radar interface | Supply the measured gap, front speed and radar availability | R3, R7, R12 | S1–S4, S6 |
| B06 Own-speed interface | Supply the follower speed used in the gap policy and control | R3 | S1, S2, S9 |
| B07 Safety supervisor | On detected radar loss, request SafeStop and suppress normal gap control using the last radar value | R12 | S6 |
| B08 Mode manager | Select ACC after 300 ms without a valid update if radar remains usable; restore CACC on the next valid update with usable radar. Give SafeStop priority on detected radar loss. | R7, R12 | S3, S4, S6 |
| B09 Gap policy | Calculate `5 m + T × own speed` and choose the larger time gap in ACC | R3, R7 | S1, S3, S4, S9 |
| B10 Distance controller | Calculate the follower command from local measurements and use predecessor acceleration in CACC | R1, R3, R4, R7, R13 | S1–S4, S9 |
| B11 Command limiter | Bound the command to −6 to +2 m/s² and pass it to the vehicle. During SafeStop, command maximum braking until stationary. | R9, R12 | S2, S6 |
| B12 Emergency notification handler | Receive the leader's emergency notification at each follower | R14 | S8 |

R2 and R13 also apply to the composition of multiple trucks in the simulation. R10 and R11 are verified at the simulation implementation level, through the thread and OpenMP work. They do not add follower blocks.

## Review with Devashish

- **Routine V2V or radar loss:** S3 drops the V2V acceleration input and keeps radar control. S6 has priority once radar loss is detected and requires braking to standstill. Check #9 for the corresponding transitions. Radar-loss detection time and any restart rule remain open.
- **Membership:** A leave request in S7 does not go straight to an independent state. B04 waits for leader acceptance before changing membership, consistent with R8.
- **Emergency:** B12 accounts for receipt in S8. Maximum delivery delay, the route to all followers and the follower action after receipt need agreement in #10, #11 and #23.
- **Parameters:** The gaps are configurable. The 0.8 s CACC and 1.6 s ACC values in #6 are initial test settings, pending tuning.
