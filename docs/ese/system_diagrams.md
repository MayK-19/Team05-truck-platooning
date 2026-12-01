# System Diagrams: Initial Draft (v0.1)

Owner: M5, with M1 and M2 for communication and control. Status: first sketches based on the current progress, not fully developed. To be reviewed and later redrawn in the SysML tool.

Contents: 1 Requirements overview, 2 Use cases, 3 Context diagram, 4 Block structure, 5 Sequence diagrams, 6 State machines, 7 Activity diagrams.

## 1. Requirements overview (groups, owners, and the blocks that satisfy them)

```mermaid
flowchart LR
    subgraph Requirements
        RSYS["System: SYS-01, SYS-02 (M5)"]
        RCOM["Communication: COM-01 to COM-05, COM-06 planned (M1)"]
        RCTL["Control: CTL-01, 02, 03, 05, CTL-04 and 06 planned (M2)"]
        RTIM["Real time and sync: TIM-01, SYN-01 (M3)"]
        RPRF["Performance and verification: PRF-01, PRF-02 and VER-01 planned (M4)"]
        RSAF["Safety: SAF-01 (M5)"]
    end
    subgraph Blocks
        BV2V[V2V Comm Unit]
        BPC[Platoon Controller]
        BMM[Mode Manager]
        BRAD[Radar Sensor]
        BMON[Platoon Monitor]
        BSIM[Simulation and test environment]
    end
    RSYS --> BMM
    RCOM --> BV2V
    RCTL --> BPC
    RCTL --> BMM
    RTIM --> BPC
    RTIM --> BMON
    RPRF --> BSIM
    RSAF --> BRAD
    RSAF --> BMM
```

## 2. Use cases

```mermaid
flowchart LR
    Driver((Driver)) --> UC6[Driver override]
    Driver --> UC5[Emergency braking]
    Leader((Leader truck)) --> UC1[Join platoon]
    Follower((Follower truck)) --> UC1
    Follower --> UC2[Follow predecessor]
    Follower --> UC3[Leave platoon]
    Follower --> UC4[Handle communication failure]
    Env((Road and other road users)) --> UC5
```

Refined with activity diagrams: join, follow, handle communication failure (see section 7).

## 3. Context diagram (analysis architecture, 13 blocks)

```mermaid
flowchart LR
    subgraph Platoon System
        LT[Leader Truck]
        FT[Follower Truck]
        PM[Platoon Monitor]
    end
    subgraph Truck functions
        V2V[V2V Comm Unit]
        PC[Platoon Controller]
        MM[Mode Manager]
        RAD[Radar Sensor]
        SPD[Speed and Position Sensor]
        ACT[Brake and Throttle Actuator]
        HMI[Driver HMI]
    end
    CH[Wireless Channel]
    ENV[Road and Environment]
    OTH[Other Road Users]
    LT --- V2V
    FT --- V2V
    V2V --- CH
    RAD --> PC
    SPD --> PC
    V2V --> PC
    PC --> MM
    MM --> ACT
    HMI --> MM
    PM --> V2V
    ACT --> ENV
    ENV --> RAD
    OTH --> RAD
```

## 4. Block structure (block definition, first sketch)

```mermaid
classDiagram
    class Platoon
    class Truck
    class LeaderTruck
    class FollowerTruck
    class V2VCommUnit
    class PlatoonController
    class ModeManager
    class RadarSensor
    class SpeedPositionSensor
    class Actuator
    class DriverHMI
    class PlatoonMonitor
    Platoon "1" *-- "1" LeaderTruck
    Platoon "1" *-- "1..4" FollowerTruck
    Platoon "1" *-- "1" PlatoonMonitor
    Truck <|-- LeaderTruck
    Truck <|-- FollowerTruck
    Truck *-- V2VCommUnit
    Truck *-- PlatoonController
    Truck *-- ModeManager
    Truck *-- RadarSensor
    Truck *-- SpeedPositionSensor
    Truck *-- Actuator
    LeaderTruck *-- DriverHMI
```

## 5. Sequence diagrams (interaction with the environment)

### 5.1 Following the predecessor (normal operation)

```mermaid
sequenceDiagram
    participant ENV as Environment
    participant RAD as Radar Sensor
    participant V2V as V2V Comm Unit
    participant PC as Platoon Controller
    participant ACT as Actuator
    loop every 20 ms
        ENV->>RAD: position of preceding truck
        RAD->>PC: gap and relative speed
        V2V->>PC: latest beacon of predecessor
        PC->>ACT: acceleration command
        ACT->>ENV: braking or throttle
    end
```

### 5.2 Join platoon

```mermaid
sequenceDiagram
    participant C as Candidate truck
    participant L as Leader truck
    C->>L: JOIN_REQ
    L-->>C: JOIN_ACK accepted
    Note over C: approaches predecessor in ACC, then CACC
```

### 5.3 Communication loss

```mermaid
sequenceDiagram
    participant P as Predecessor
    participant F as Follower comm unit
    participant M as Mode Manager
    participant PC as Platoon Controller
    P->>F: BEACON
    Note over P,F: beacons are lost
    Note over F: 300 ms without valid beacon
    F->>M: comm_lost
    M->>PC: use ACC with larger time gap
    P->>F: valid BEACONs again
    F->>M: comm_restored
    M->>PC: back to CACC
```

### 5.4 Emergency braking

```mermaid
sequenceDiagram
    participant D as Driver
    participant H as Driver HMI
    participant L as Leader truck
    participant F as Follower trucks
    participant ACT as Actuators
    D->>H: emergency trigger
    H->>L: emergency event
    L->>F: EMERGENCY_BRAKE
    L->>ACT: maximum braking
    F->>ACT: maximum braking
    Note over F: radar-based ACC remains as backup if the message is lost
```

## 6. State machines (first sketches)

### 6.1 Communication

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

### 6.2 Truck mode

```mermaid
stateDiagram-v2
    [*] --> Standalone
    Standalone --> Joining : join accepted
    Joining --> Following_CACC : gap reached
    Following_CACC --> Following_ACC : comm_lost
    Following_ACC --> Following_CACC : comm_restored
    Following_CACC --> Emergency : emergency
    Following_ACC --> Emergency : emergency
    Following_CACC --> Standalone : leave
    Following_ACC --> Standalone : leave
    Emergency --> Standalone : stopped
```

## 7. Activity diagrams
Join platoon, follow predecessor and handle communication failure are in `activity_diagrams.md`.

## Not yet done (planned)
Parametric constraint diagrams, allocation diagram, internal block diagrams, state machines for a third component, hardware mapping, fault trees. Consistency check between diagrams and review by another member.
