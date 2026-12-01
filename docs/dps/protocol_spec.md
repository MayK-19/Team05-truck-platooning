# V2V Communication: Initial Concept (DRAFT v0.1)

Owner: M1. Status: first idea, not validated. Related: REQ-COM-01 to 05.

## Data exchanged between trucks
| Data | Local | Exchanged |
|---|---|---|
| Own speed, position, acceleration | yes | yes |
| Gap to predecessor (radar) | yes | no |
| Predecessor speed and acceleration | no | yes |
| Own mode | yes | yes |

A truck can keep a safe gap with radar alone. Communication improves performance.

## Messages (first list, formats to be defined)
| Message | Purpose |
|---|---|
| BEACON | periodic state of a truck |
| JOIN_REQ / JOIN_ACK | truck joins the platoon |
| LEAVE | truck leaves the platoon |
| EMERGENCY_BRAKE | hard braking of the whole platoon |

## Idea for unreliable communication
- Sequence numbers to detect duplicated and reordered messages.
- A timeout (starting value 300 ms) to detect lost communication.
- Time is measured on each truck's own clock, so no clock synchronization is expected.

## Communication state machine (first sketch)
```mermaid
stateDiagram-v2
    [*] --> Standalone
    Standalone --> Joining : start_join
    Joining --> Connected : JOIN_ACK
    Joining --> Standalone : rejected or no reply
    Connected --> Degraded : timeout, comm_lost
    Degraded --> Connected : messages valid again, comm_restored
    Connected --> Standalone : leave
```

## Sequence diagram: join (first sketch)
```mermaid
sequenceDiagram
    participant C as Candidate
    participant L as Leader
    C->>L: JOIN_REQ
    L-->>C: JOIN_ACK
    Note over C: approaches predecessor
```

## Open points
- Message formats and timing values
- How the channel is simulated (in-process first, UDP later)
- Leader failure and security: out of scope for now
