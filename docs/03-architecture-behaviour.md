# Phase 3 – System architecture and behaviour modelling

Every diagram is a [draw.io](https://www.drawio.com/) file in [diagrams/](diagrams/). Open the `.drawio` file in draw.io (diagrams.net) to edit it. The `.svg` next to it is the picture shown here.

**After you change a diagram:** *File → Export as → SVG* and replace the `.svg` with the same name, so GitHub shows the new picture.

| Diagram | Editable file | Author |
|---|---|---|
| Blocks | `diagrams/blocks.drawio` | team |
| Follower context | `diagrams/context_onboard.drawio` | Daniel |
| Twelve-block analysis architecture | `diagrams/blocks_analysis.drawio` | Daniel |
| Activity: follow the front truck | `diagrams/activity_follow.drawio` | team |
| Activity: join | `diagrams/activity_join.drawio` | team |
| Activity: emergency brake | `diagrams/activity_emergency.drawio` | Daniel |
| State machine | `diagrams/state_machine.drawio` | team |
| Sequence: lost messages | `diagrams/sequence_lost.drawio` | team |
| Sequence: join | `diagrams/sequence_join.drawio` | team |

Use cases are in [02-requirements.md](02-requirements.md). Daniel's notes on his diagrams: [diagrams/task1_analysis_review.md](diagrams/task1_analysis_review.md).

## 1. Structure

### Blocks and system boundary

The dashed box is the follower truck. The truck in front and the road are outside.

![Blocks](diagrams/blocks.svg)

| Block | Responsibility | Inputs | Outputs |
|---|---|---|---|
| Radio | Receives the messages of the truck in front, sends our own | wireless messages | messages to the controller |
| Radar | Measures distance and speed of the truck in front | the truck in front | gap, front speed |
| Speed sensor | Measures own speed | motor | own speed |
| Controller | Decides the acceleration (see Phase 4, §3) | messages, gap, speeds | acceleration |
| Motor and brakes | Turn the acceleration into movement | acceleration | new speed and position |

### Follower context and detailed blocks (Daniel)

![Follower context](diagrams/context_onboard.svg)

![Twelve-block analysis architecture](diagrams/blocks_analysis.svg)

## 2. Behaviour

### State machine of a truck

CACC = radar and messages. ACC = radar only. SafeStop = brake until standing.

![State machine](diagrams/state_machine.svg)

| State | Meaning | Leaves when |
|---|---|---|
| Alone | Not part of a platoon | join request is sent |
| Joining | Waiting for the leader's answer | leader says yes (CACC) or no (Alone) |
| CACC | Radar and messages, small gap | no new message for 300 ms (ACC), radar fails (SafeStop), leave (Alone) |
| ACC | Radar only, big gap | new message arrives (CACC), radar fails (SafeStop), leave (Alone) |
| SafeStop | Brake until standing | end |

### Activity: follow the front truck (one cycle)

![Activity: follow](diagrams/activity_follow.svg)

### Activity: join the platoon (later extension)

![Activity: join](diagrams/activity_join.svg)

### Activity: emergency brake – follower response (Daniel)

![Emergency response activity](diagrams/activity_emergency.svg)

## 3. Communication behaviour

### Sequence: normal driving and lost messages

![Sequence: lost messages](diagrams/sequence_lost.svg)

### Sequence: join (later extension)

![Sequence: join](diagrams/sequence_join.svg)

## 4. Still to do in the models

- Internal block diagram and parametric diagram (Daniel).
- Fault trees belong to Phase 7.
