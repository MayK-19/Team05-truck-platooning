# SysML Analysis Model: Initial Sketch (DRAFT v0.1)

Owner: M5. Status: first sketch, to be drawn in a SysML tool.

## Use cases (first list)
Join platoon, follow predecessor, leave platoon, handle communication failure, emergency braking, driver override.
Three refined with activity diagrams (first version, see `activity_diagrams.md`): join, follow, handle communication failure.

## Blocks (first list, 13)
Leader Truck, Follower Truck, Platoon Monitor, V2V Comm Unit, Platoon Controller, Mode Manager, Radar Sensor, Speed and Position Sensor, Brake and Throttle Actuator, Driver HMI, Wireless Channel, Road/Environment, Other Road Users.

## Hazards considered for fault trees
1. Follower collides with predecessor.
2. Platoon keeps using data from a dead link.

## Open points
Tool choice, review of the activity diagrams, sequence diagrams, constraints, allocation, fault trees.
