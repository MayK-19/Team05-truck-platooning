# Activity Diagrams for Three Use Cases (DRAFT v0.1)

Owner: M5. Status: first version, to be reviewed. Related requirements: REQ-COM-03, REQ-COM-04, REQ-CTL-01 to 03, REQ-SAF-01.
Notation: UML/SysML activity style (start, end, actions, decisions, swimlanes), drawn as Mermaid flowcharts. If the tool for the final model is Papyrus or diagrams.net, the same structure is redrawn there.

## UC1 Join platoon (REQ-COM-04)

```mermaid
flowchart TD
    subgraph Candidate
        A([Start]) --> B[Send JOIN_REQ]
        B --> C{Reply within 200 ms?}
        C -- no --> D{Retries below 3?}
        D -- yes --> B
        D -- no --> Z1([End: join failed])
        C -- yes --> H{Accepted?}
        H -- no --> Z2([End: stay standalone])
        H -- yes --> I[Approach predecessor in ACC]
        I --> J{Gap close to desired gap?}
        J -- no --> I
        J -- yes --> K[Switch to CACC]
        K --> Z3([End: joined])
    end
    subgraph Leader
        L[Receive JOIN_REQ] --> M{Platoon below 5 trucks and state ok?}
        M -- yes --> N[Send JOIN_ACK accepted]
        M -- no --> O[Send JOIN_ACK rejected]
    end
    B -.-> L
    N -.-> H
    O -.-> H
```

## UC2 Follow predecessor (one control cycle, every 20 ms) (REQ-CTL-01, 02, 03, SAF-01)

```mermaid
flowchart TD
    A([Start of cycle]) --> B[Read radar gap and relative speed]
    B --> C{Radar data valid?}
    C -- no --> D[Request driver handover and brake safely]
    D --> Z([End])
    C -- yes --> E{Emergency trigger?}
    E -- yes --> F[Apply maximum braking]
    E -- no --> G{Beacon from predecessor fresh, within 300 ms?}
    G -- yes --> H[Mode CACC: small time gap, use predecessor acceleration]
    G -- no --> I[Mode ACC: larger time gap, radar only]
    H --> J[Compute desired gap]
    I --> J
    J --> K[Compute acceleration from gap error and relative speed]
    K --> L[Limit acceleration]
    L --> M[Send command to brake and throttle actuator]
    F --> M
    M --> N[Wait for next cycle]
    N --> A
```

## UC4 Handle communication failure (REQ-COM-03, CTL-03)

```mermaid
flowchart TD
    A([Start: platoon driving in CACC]) --> B{Valid beacon received?}
    B -- yes --> C[Reset timeout timer]
    C --> B
    B -- no --> D{300 ms without valid beacon?}
    D -- no --> B
    D -- yes --> E[Raise event comm_lost]
    E --> F[Switch to ACC, increase time gap]
    F --> G[Keep gap with radar only]
    G --> H{Valid beacons received again?}
    H -- no --> I{Degraded too long?}
    I -- no --> G
    I -- yes --> J[Request driver handover]
    J --> Z1([End: standalone])
    H -- yes --> K{3 valid beacons in a row?}
    K -- no --> G
    K -- yes --> L[Raise event comm_restored]
    L --> M[Switch back to CACC, reduce time gap]
    M --> Z2([End: back in CACC])
```

## Notes
- The event names `comm_lost` and `comm_restored` match the communication and mode state machines.
- All numbers (200 ms, 300 ms, 3 retries, 3 beacons) are starting values.
- The handover limit in UC4 ("degraded too long", planned value 10 s) belongs to the planned requirement REQ-CTL-06.
- Still to do: check consistency with the sequence diagrams and state machines, and review by another member.
