# Control Behaviour: Initial Concept (DRAFT v0.1)

Owner: M2. Status: first idea, not validated. Related: REQ-CTL-01, 02, 03, 05.

## Idea
Each follower keeps a gap to its predecessor that grows with speed (time-gap policy).

| Mode | Information used | Time gap |
|---|---|---|
| CACC | radar + data from the predecessor | small |
| ACC | radar only | larger |

When communication fails, the truck falls back from CACC to ACC and opens the gap. Emergency braking overrides the controller.

## Assumptions (to be written down and checked)
Maximum speed, braking capability, actuator delay, radar accuracy, communication latency.

## Control (first idea)
A simple controller on gap error and relative speed. Gains and limits to be tuned in simulation.

## Mode state machine (first sketch)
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

## Open points
- Parameters and tuning
- How to show stability (simulation first)
- Radar failure handling
