# System models (ESE Tasks 1 and 2)

First versions, drawn with Mermaid so they can be viewed and reviewed on GitHub. To be redrawn in a SysML tool.
Sequence diagrams and the state machine are in [communication.md](communication.md).

## Use cases

```mermaid
flowchart LR
    Driver((Driver))
    Follower((Follower truck))
    subgraph Platoon system
        U1([Drive the platoon])
        U2([Emergency brake])
        U3([Join platoon])
        U4([Follow front truck])
        U5([Leave platoon])
    end
    Driver --- U1
    Driver --- U2
    Follower --- U3
    Follower --- U4
    Follower --- U5
```

## Blocks and system boundary

Inside the box is our system. The driver, the road and the truck in front are outside.

```mermaid
flowchart LR
    Driver
    Front[Truck in front]
    Road[Road]
    subgraph Follower truck
        Radio
        Radar
        Speed[Speed sensor]
        Controller
        Motor[Motor and brakes]
    end
    Leader[Leader truck]
    Driver --> Leader
    Front -- message --> Radio
    Front -. distance .-> Radar
    Radio --> Controller
    Radar --> Controller
    Speed --> Controller
    Controller --> Motor
    Motor --> Road
```

## Activity diagram: follow the front truck (one cycle)

```mermaid
flowchart TD
    A([Start cycle]) --> B{New message?}
    B -- yes --> C[Set missed = 0]
    B -- no --> D[missed = missed + 1]
    C --> E{missed less than 3?}
    D --> E
    E -- yes --> F[CACC: time gap 0.8 s]
    E -- no --> G[ACC: time gap 1.6 s]
    F --> H[Read radar]
    G --> H
    H --> I[Calculate and limit acceleration]
    I --> J[Drive and send own message]
    J --> K([Wait 100 ms])
```

## Activity diagram: join the platoon (planned)

```mermaid
flowchart TD
    A([Start]) --> B[Send join request to leader]
    B --> C{Platoon has fewer than 5 trucks?}
    C -- no --> D([Rejected, stay alone])
    C -- yes --> E[Drive up to the last truck]
    E --> F{Distance reached?}
    F -- no --> E
    F -- yes --> G([Joined, CACC])
```

## From model to code

| Block or step | Code |
|---|---|
| Controller | `control()`, `desired_gap()` in `platoon.h` |
| Motor and brakes | `move_truck()` in `platoon.h` |
| Radio | `message[]` in `platoon_threads.c` |
| Radar | reading `truck[id - 1]` in `follower_thread()` |
| Follower activity diagram | `follower_thread()` |

## Hardware idea (not built)

| Block | Possible part |
|---|---|
| Controller | microcontroller board |
| Radar | distance sensor |
| Radio | wireless module |
| Motor and brakes | small motor with driver |

## Safety: dangers to analyse

1. A follower crashes into the truck in front (radar fails, brakes too weak, controller wrong).
2. A follower trusts old messages (timeout not detected).

## Still to do

Fault trees, parametric diagram, internal block diagram.
