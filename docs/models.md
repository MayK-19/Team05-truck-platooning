# System models (ESE Tasks 1 and 2)

First versions. Every diagram is a [draw.io](https://www.drawio.com/) file in [diagrams/](diagrams/) (open the `.drawio` file in draw.io or diagrams.net to edit it). The `.svg` next to it is the picture shown here. To be redrawn in a SysML tool later.

Sequence diagrams and the state machine are in [communication.md](communication.md).

| Diagram | File |
|---|---|
| DDS architecture | `diagrams/dds_architecture.drawio` |
| MQTT versus DDS | `diagrams/mqtt_vs_dds.drawio` |
| Use cases | `diagrams/use_cases.drawio` |
| Blocks | `diagrams/blocks.drawio` |
| Activity: follow the front truck | `diagrams/activity_follow.drawio` |
| Activity: join | `diagrams/activity_join.drawio` |
| State machine | `diagrams/state_machine.drawio` |
| Sequence: lost messages | `diagrams/sequence_lost.drawio` |
| Sequence: join | `diagrams/sequence_join.drawio` |

**After you change a diagram in draw.io:** use *File → Export as → SVG* and replace the `.svg` file with the same name, so GitHub shows the new picture.

## Use cases

![Use cases](diagrams/use_cases.svg)

## Blocks and system boundary

Inside the dashed box is our system. The truck in front and the road are outside.

![Blocks](diagrams/blocks.svg)

## Activity diagram: follow the front truck (one cycle)

![Activity: follow](diagrams/activity_follow.svg)

## Activity diagram: join the platoon (planned)

![Activity: join](diagrams/activity_join.svg)

## From model to code

| Block or step | Code |
|---|---|
| Controller | `control()`, `desired_gap()` in `platoon.h` |
| Motor and brakes | `move_truck()` in `platoon.h` |
| Radio | the topic `WirelessMsg` in `platoon_dds.c` (in `platoon_threads.c`: the array `message[]`) |
| Radar | the topic `RoadState` in `platoon_dds.c` (in `platoon_threads.c`: reading `truck[id - 1]`) |
| Message check (timeout) | `link_update()` in `platoon.h` |
| Follower activity diagram | the loop in `main()` of `platoon_dds.c`, or `follower_step()` in `platoon_threads.c` |

## Hardware idea (not built)

| Block | Possible part |
|---|---|
| Controller | small Linux board (can run Cyclone DDS directly) |
| Radar | distance sensor |
| Radio | wireless module; DDS runs on top |
| Motor and brakes | small motor with driver |

For a very small microcontroller there is also Micro XRCE-DDS, where a small client talks to a DDS agent. We have not tried it.

## Safety: dangers to analyse

1. A follower crashes into the truck in front (radar fails, brakes too weak, controller wrong).
2. A follower trusts old messages (timeout not detected).
3. A follower trusts old data from the communication layer (stale `RoadState`).

## Still to do

Fault trees, parametric diagram, internal block diagram.
