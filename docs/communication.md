# Communication between trucks (DPS Task 1)

## What does a truck need to know?

| Information | Where it comes from |
|---|---|
| Own speed and position | Own sensors (local) |
| Distance to the truck in front | Own radar (local) |
| Speed of the truck in front | Own radar (local) |
| Acceleration of the truck in front | **Message** from that truck |

So a follower can still drive safely without messages. Messages let it react earlier and drive closer.

## Messages

| Message | Content | When | In code? |
|---|---|---|---|
| State message | message number, acceleration | every 100 ms | Yes |
| Join request / answer | truck ID, yes or no | when joining | Planned |
| Leave | truck ID | when leaving | Planned |
| Emergency brake | truck ID | at once | Planned |

In the simulation, the "wireless link" is a shared array. To break the link, the sender does not write its message.

## When something goes wrong

| Problem | What the follower does |
|---|---|
| Message lost or late | Counts the cycles without a new message. After 3 (300 ms) it switches to radar only. |
| Message repeated or out of order | Its number is not higher than the last one, so it does not count as new. |
| Messages come back | Switches back when the next new message arrives. |

## Truck state machine

CACC = radar and messages. ACC = radar only. Only the CACC ↔ ACC part is in the code now.

```mermaid
stateDiagram-v2
    [*] --> Alone
    Alone --> Joining : send join request
    Joining --> CACC : leader says yes
    Joining --> Alone : leader says no
    CACC --> ACC : no new message for 300 ms
    ACC --> CACC : new message arrives
    CACC --> Alone : leave
    ACC --> Alone : leave
    CACC --> SafeStop : radar fails
    ACC --> SafeStop : radar fails
    SafeStop --> [*]
```

## Sequence diagram: normal driving and lost messages

```mermaid
sequenceDiagram
    participant F as Front truck
    participant B as Follower
    loop every 100 ms
        F->>B: state message (number, acceleration)
        B->>B: read radar, set acceleration
    end
    F--xB: messages lost
    Note over B: 300 ms without new message, switch to ACC
    F->>B: new message
    Note over B: switch back to CACC
```

## Sequence diagram: join (planned)

```mermaid
sequenceDiagram
    participant N as New truck
    participant L as Leader
    N->>L: join request
    L-->>N: yes or no
    Note over N: if yes, drive up to the last truck
```

## Time and clocks

| Topic | Our choice |
|---|---|
| Simulation time | cycle number × 0.1 s |
| Physical time | threads wait 100 ms with `usleep`, so a real cycle is a bit longer |
| Logical order | the message number shows which message is newer |
| Timeout | each follower counts **its own** cycles, so trucks do not need the same clock |
| Clock synchronization (Cristian, Berkeley) | not needed for control; useful later to compare log files |
| Lamport clocks | could order events like two join requests; not needed yet |
| View of the whole platoon | only our monitor has it, because all data is in one program. Real trucks always see slightly old data. |
| Network split | a truck that hears nothing keeps driving in ACC with a bigger distance |
