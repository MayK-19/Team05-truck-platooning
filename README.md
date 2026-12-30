# Issue #9 – State Machine and Activity Diagrams

## 1. Objective

The objective of this task is to model the behaviour of a truck in the platooning system using a state machine diagram and activity diagrams.

The diagrams describe how a truck follows another truck, joins a platoon and responds to emergency braking.

## 2. State Machine Diagram

**File:** `state_machine.drawio`

The state machine diagram represents the different operating states of a follower truck and the conditions that cause transitions between them.

### Main states

- **CACC:** The follower uses radar information and valid V2V messages to maintain the desired distance.
- **ACC:** The follower uses radar information only when valid V2V messages are unavailable for 300 ms.
- **SafeStop:** The follower activates safe stopping when radar data is lost.
- **Stopped:** The truck has completed the stopping process.

### Main transitions

- CACC → ACC: V2V communication is unavailable for 300 ms.
- ACC → CACC: Valid V2V communication is restored.
- CACC / ACC → SafeStop: Radar data becomes invalid.
- SafeStop → Stopped: The truck reaches zero speed.

## 3. Activity Diagram – Follow Front Truck

**File:** `activity_follow.drawio`

This diagram describes how a follower truck maintains a safe following distance behind the truck in front.

### Main workflow

1. Receive radar measurements and V2V information.
2. Check whether radar data is valid.
3. If radar data is invalid, activate SafeStop.
4. If radar data is valid, check V2V availability.
5. Select CACC or ACC mode.
6. Calculate the desired following distance.
7. Calculate the distance error.
8. Determine the required acceleration or deceleration.
9. Apply acceleration limits.
10. Send the control command to the vehicle.

The process repeats during normal following operation.

## 4. Activity Diagram – Join Platoon

**File:** `activity_join.drawio`

This diagram describes how a new truck requests permission to join an existing platoon.

### Main workflow

1. A new truck initiates a join request.
2. The request is sent to the platoon leader.
3. The leader checks the request and available platoon capacity.
4. The leader approves or rejects the request.
5. The decision is communicated to the requesting truck.
6. If approved, the truck joins the platoon.
7. If rejected, the truck remains outside the platoon.

## 5. Activity Diagram – Emergency Braking

**File:** `[activity_emergency.drawio](https://raw.githubusercontent.com/MayK-19/Team05-truck-platooning/24b0d6370680c39014562e9cb8ce8779581cbb03/3.%20docs/diagrams/Activity_Emergency.svg)`

This diagram describes the behaviour of a follower truck when an emergency braking notification is received.

### Main workflow

1. The leader detects an emergency situation and initiates emergency braking.
2. An emergency braking notification is sent to the followers.
3. The follower receives the emergency notification.
4. The follower activates emergency braking.
5. The braking command is applied within the permitted acceleration limits.
6. The follower reduces its speed and responds to the emergency condition.

## 6. Requirements Addressed

- **R7:** Switch to radar-based ACC when valid V2V messages are unavailable for 300 ms.
- **R12:** Activate SafeStop when radar data is lost.

The join and emergency activity diagrams also represent the corresponding platoon-management and emergency-response workflows.

## 7. Deliverables

| Diagram | File |
|---|---|
| State Machine Diagram | `state_machine.drawio` |
| Activity Diagram – Follow | `activity_follow.drawio` |
| Activity Diagram – Join | `activity_join.drawio` |
| Activity Diagram – Emergency | `activity_emergency.drawio` |

All diagrams are provided in editable Draw.io format.

## 8. Conclusion

The diagrams provide a behavioural representation of the truck platooning system. They describe the operating states of a follower truck and the workflows for following, joining and emergency braking.

These models serve as a reference for the implementation and further integration of the truck platooning system.
