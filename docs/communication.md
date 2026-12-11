# Communication between trucks (DPS Task 1)

We use **DDS** (Data Distribution Service) for the messages between trucks. The reasons are in the [README](../README.md#why-dds-and-not-mqtt). This page shows how it works in our project.

## The idea in 4 sentences

1. Every truck is its own program.
2. A truck **writes** data to a **topic** (like a named mailbox) and **reads** the topics of the truck in front.
3. DDS delivers the data. There is no server and no address to configure; the trucks find each other by themselves.
4. If the data stops, the follower notices and drives with the radar only.

![DDS architecture](diagrams/dds_architecture.svg)

## What does a truck need to know?

| Information | Where it comes from |
|---|---|
| Own speed and position | Own sensors (local) |
| Distance to the truck in front | Own radar (local) |
| Speed of the truck in front | Own radar (local) |
| Acceleration of the truck in front | **Message** from that truck (DDS) |

So a follower can still drive safely without messages. Messages let it react earlier and drive closer.

## Topics

Defined in [src/platoon_msgs.idl](../src/platoon_msgs.idl). `truck_id` is the **key**: it makes every truck its own object, so the data of different trucks does not overwrite each other.

| Topic | Content | When | In code? |
|---|---|---|---|
| `WirelessMsg` | truck_id, message number (`seq`), acceleration | every 100 ms | Yes |
| `RoadState` | truck_id, position, speed | every 100 ms | Yes (stands in for the radar) |
| `JoinRequest` / `JoinAnswer` | truck ID, yes or no | when joining | Planned |
| `Leave` | truck ID | when leaving | Planned |
| `EmergencyBrake` | truck ID | at once | Planned |

**Why two topics?** `WirelessMsg` is what the radio would carry. `RoadState` is only there because we have no real radar: in a real truck the radar *measures* the front truck. In the simulation the front truck publishes the values. When the link is broken, only `WirelessMsg` stops, like in reality.

## Quality of service (QoS)

QoS means the settings that tell DDS how to deliver. This is the part where DDS is much richer than MQTT.

| Setting | Our value | Why |
|---|---|---|
| Reliability | **best effort** | Old driving data is useless. Resending lost data would only add delay. The next message comes in 100 ms anyway. |
| History | **keep last 1** | A reader only wants the newest value. |
| Deadline | planned: 300 ms | DDS itself reports "no new data for 300 ms". Today we count the cycles ourselves (see below), so the Pthreads and DDS versions behave the same. |
| Liveliness | planned | DDS itself reports that a truck is gone. |

## How the code does it ([src/platoon_dds.c](../src/platoon_dds.c))

One loop pass = one cycle = 100 ms:

| Step | Code |
|---|---|
| Take new `WirelessMsg` from the front truck | `dds_take(msg_reader, ...)` |
| Take newest position and speed ("radar") | `dds_take(road_reader, ...)` |
| Check if messages are still coming | `link_update()` in `platoon.h` |
| Decide acceleration | `control()` in `platoon.h` |
| Drive | `move_truck()` in `platoon.h` |
| Send position and speed, send message | `dds_write(...)` |

Only the lines with `dds_` are about communication. The driving logic is the same as in the Pthreads and OpenMP versions.

To break the link, a truck simply does **not** call `dds_write` for `WirelessMsg` between 4 s and 7 s (`link_is_broken()`).

## When something goes wrong

| Problem | What the follower does |
|---|---|
| Message lost or late | Counts the cycles without a new message. After 3 (300 ms) it switches to radar only. |
| Message repeated or out of order | Its number is not higher than the last one, so it does not count as new. |
| Messages come back | Switches back when the next new message arrives. |
| Truck program crashes or stops | Its `WirelessMsg` and its `RoadState` both stop. After 300 ms the follower switches to ACC **and** treats the radar as failed: it brakes with the maximum braking (SafeStop) until it stands. Without this, it would keep using the last radar value and drive into the truck. |

## Truck state machine

CACC = radar and messages. ACC = radar only. In the code now: CACC ↔ ACC, and "radar data stops for 300 ms → SafeStop" (DDS version). Join and leave are planned.

![State machine](diagrams/state_machine.svg)

## Sequence diagram: normal driving and lost messages

![Sequence: lost messages](diagrams/sequence_lost.svg)

## Sequence diagram: join (planned)

![Sequence: join](diagrams/sequence_join.svg)

## Time and clocks

| Topic | Our choice |
|---|---|
| Simulation time | cycle number × 0.1 s |
| Physical time | each truck waits until the next 100 ms tick (`clock_nanosleep` with an absolute time, so the cycle does not drift) |
| Logical order | the message number shows which message is newer |
| Timeout | each follower counts **its own** cycles, so trucks do not need the same clock |
| Clock synchronization (Cristian, Berkeley) | not needed for control; useful later to compare log files |
| Lamport clocks | could order events like two join requests; not needed yet |
| View of the whole platoon | nobody has it. Each truck sees only the front truck, and its data is up to one cycle (100 ms) old. |
| Network split | a truck that hears nothing keeps driving in ACC with a bigger distance |

## Known limits

- **Safe stop is simple.** The follower brakes with the maximum braking until it stands. It does not know where the truck in front is any more, and 300 ms of detection time plus the braking distance (about 33 m from 20 m/s) can be longer than the gap. A real truck would have its own radar, which does not depend on the other truck's program.
- **Old radar values.** The "radar" value comes over DDS, so it can be up to 100 ms old. At 20 m/s that is up to 2 m. The follower then thinks the gap is a bit bigger than it is. A real radar measures the current gap.
- **Everything runs on one PC.** Real network delay and Wi-Fi loss are not tested. DDS over a real wireless link is a next step.
- **No security.** DDS has a security standard (authentication, encryption). We do not use it. Security is not in scope.
