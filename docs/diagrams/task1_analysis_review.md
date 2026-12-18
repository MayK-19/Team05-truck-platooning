# Task 1 - analysis diagrams for review

These additions are aligned with the DDS prototype in `test` at `a1b2e25`. They supplement the existing models without replacing the team's diagrams or editing `models.md`. Each diagram has a matching editable `.drawio` file and an `.svg` preview.

## Follower context

[Editable draw.io file](context_onboard.drawio)

![Follower context](context_onboard.svg)

The system boundary is the follower truck. `WirelessMsg` carries the preceding truck's acceleration. `RoadState` is the simulation's radar proxy; both streams come from the preceding process, so they are not independent physical sensors. Membership and emergency coordination with the leader remain planned.

## Analysis architecture: twelve blocks

[Editable draw.io file](blocks_analysis.drawio)

![Twelve-block analysis architecture](blocks_analysis.svg)

The filled diamonds denote composition. The twelve leaf blocks are analysis responsibilities, not twelve claimed source files. Existing Radio, Radar, Speed sensor, Controller and Motor/brakes responsibilities remain recognizable. DDS state exchange and simple SafeStop exist in the current code; membership and dedicated emergency handling remain planned.

## Third activity: Emergency brake - follower response

[Editable draw.io file](activity_emergency.drawio)

![Emergency response activity](activity_emergency.svg)

This refines the existing Emergency brake use case, alongside the team's Follow and Join activities. It places the planned R14 emergency response in the existing DDS driving cycle.

- WirelessMsg loss for three local cycles causes ACC through `link_update()`.
- Missing RoadState for three cycles latches `safe_stop`; maximum braking then takes priority.
- The code has no SafeStop recovery reset. Returning data must not be drawn as clearing the latch.
- `EmergencyBrake` is not implemented in the IDL or executable logic. Its event format, permitted sources, delivery route, braking policy and reset condition need agreement.
- DDS Deadline and Liveliness remain planned. Current missing-data checks count local cycles.
- KEEP_LAST(1) does not establish true data age; RoadState has no sequence number or timestamp.

These are analysis diagrams for review, not evidence that R12 or R14 has been fully validated. Please check the follower boundary, emergency extension point and block responsibilities against the communication and control design.
