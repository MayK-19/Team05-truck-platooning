## 1.  Objective

Design a simple distance controller that maintains a safe distance between trucks and can be explained and tested.

## 2. Control Behaviour Overview

The leader truck is controlled by a human driver, while the follower trucks use an automated distance controller.

The follower uses radar information to obtain the distance and speed of the truck ahead. Vehicle-to-Vehicle (V2V) communication provides additional information, such as the acceleration of the front truck.

The controller calculates the desired following distance based on the follower's current speed and the selected time gap. It then compares the actual distance with the desired distance and calculates the required acceleration or deceleration.

The controller operates in two modes:

- **Cooperative Adaptive Cruise Control (CACC):** Uses radar information and valid V2V communication.
- **Adaptive Cruise Control (ACC):** Uses radar information when V2V communication is unavailable and maintains a larger following distance.

If no new valid V2V message is received for three consecutive control cycles (300 ms), the follower switches from CACC to ACC.

If radar information becomes unavailable, the follower enters SafeStop behaviour.


## 3. Desired Gap Calculation

The desired distance depends on the speed of the following truck.

[
d_{desired}=d_{base}+T_g \times v_{own}
]

Where:

(d_{base}) = minimum base distance.

(T_g) = configurable time-gap parameter.

(v_{own}) = speed of the following truck.

The time-gap value will be determined during later controller tuning.

## 4. Acceleration Calculation

The controller calculates the difference between the actual and desired distance.

[
error=d_{real}-d_{desired}
]

The acceleration command is calculated as:

[
a=0.2 \times error+0.8 \times(v_{front}-v_{own})
]

In CACC mode, the front truck's acceleration is also considered:

[
a=a+0.5 \times a_{front}
]

This allows the follower to adjust its speed based on the distance and relative speed of the trucks.

## 5. Acceleration Limits

The calculated acceleration is restricted to:

[
-6 \leq a \leq 2 \text{ m/s}^2
]

This limits the maximum braking and acceleration commands.

## 6. Assumptions

Trucks travel on a straight road.

Radar measurements are assumed to be accurate.

Truck length is not modelled.

Braking delay is not considered in the initial controller design.

## 7. Failure Handling

V2V message loss: Switch to radar-based ACC operation with a larger following gap.

Radar data loss: Enter SafeStop and apply braking until the truck stops.

Emergency braking: An emergency-brake message is used to inform other trucks.

## 8. Acceptance Criteria

Desired gap formula documented.

Acceleration formula documented.

Acceleration limits defined.

Assumptions and failure handling documented.

Design reviewed and accepted.

Related Documents

docs/03-control-behaviour.md

docs/04-technical-design.md

Implementation and Review Record

Implementation status: Design documentation.

Review status: Pending.

Pull request: To be added.# Issue #12 – Control Behaviour Design

## 1. Issue Information

| Field | Details |
|---|---|
| Issue | [#12 – Control Behaviour Design](https://github.com/MayK-19/Team05-truck-platooning/issues/12) |
| Phase | Phase 4 – Technical Design and Decisions |
| Sprint | Sprint 2 |
| Owner | Deepa Halapeti |
| Reviewer | Prasad Hule |
| Priority | High |
| Requirements | R3, R4, R9 |
| Main document | `docs/03-control-behaviour.md` |
| Technical design | `docs/04-technical-design.md` |

## 2. Objective

The objective of this issue is to design a distance controller that can be clearly explained, implemented and tested.

The controller is responsible for maintaining the desired following distance between a follower truck and the truck directly ahead of it.

The design defines:

- The desired distance calculation.
- The acceleration and deceleration calculation.
- The acceleration limits.
- The assumptions used by the controller.
- The expected behaviour during communication and sensor failures.

The design should be simple enough to understand and test while providing appropriate following behaviour for the truck platooning system.

## 3. Control Behaviour Overview

The leader truck is controlled by a human driver, while the follower trucks use an automated distance controller.

The follower uses radar information to obtain the distance and speed of the truck ahead. Vehicle-to-Vehicle (V2V) communication provides additional information, such as the acceleration of the front truck.

The controller calculates the desired following distance based on the follower's current speed and the selected time gap. It then compares the actual distance with the desired distance and calculates the required acceleration or deceleration.

The controller operates in two modes:

- **Cooperative Adaptive Cruise Control (CACC):** Uses radar information and valid V2V communication.
- **Adaptive Cruise Control (ACC):** Uses radar information when V2V communication is unavailable and maintains a larger following distance.

If no new valid V2V message is received for three consecutive control cycles (300 ms), the follower switches from CACC to ACC.

If radar information becomes unavailable, the follower enters SafeStop behaviour.

## 4. Desired Gap Calculation

### 4.1 Formula

The desired distance between the follower truck and the truck ahead depends on the follower's current speed and the selected time gap.

$$
d_{desired} = 5 + T_g \times v_{own}
$$

Where:

- \(d_{desired}\) = Desired distance between trucks (m).
- \(T_g\) = Selected time gap (s).
- \(v_{own}\) = Current speed of the follower truck (m/s).
- \(5\) = Base distance used in the desired-gap formula (m).

### 4.2 Time Gap Values

The system uses different time gaps depending on the operating mode.

| Control mode | Time gap |
|---|---:|
| CACC | 0.8 s |
| ACC | 1.6 s |

### 4.3 Example Calculation

Assume the follower truck is travelling at 20 m/s.

**CACC mode:**

$$
d_{desired} = 5 + 0.8 \times 20
$$

$$
d_{desired} = 21 \text{ m}
$$

**ACC mode:**

$$
d_{desired} = 5 + 1.6 \times 20
$$

$$
d_{desired} = 37 \text{ m}
$$

ACC uses a larger desired distance because the follower does not receive the additional acceleration information through V2V communication.

The 5 m base distance is separate from the system's 3 m minimum-distance requirement.

## 5. Acceleration Calculation

### 5.1 Distance Error

The controller compares the actual distance with the desired distance.

$$
e = d_{real} - d_{desired}
$$

Where:

- \(e\) = Distance error (m).
- \(d_{real}\) = Actual distance between trucks (m).
- \(d_{desired}\) = Desired distance (m).

### 5.2 ACC Acceleration Formula

In ACC mode, the acceleration command is calculated using the distance error and relative speed.

$$
a = 0.2e + 0.8(v_{front} - v_{own})
$$

Where:

- \(a\) = Acceleration command (m/s²).
- \(e\) = Distance error (m).
- \(v_{front}\) = Speed of the truck ahead (m/s).
- \(v_{own}\) = Speed of the follower truck (m/s).
- \(0.2\) and \(0.8\) = Controller gains.

### 5.3 CACC Acceleration Formula

In CACC mode, the acceleration of the front truck is also considered.

$$
a = 0.2e + 0.8(v_{front} - v_{own}) + 0.5a_{front}
$$

Where:

- \(a_{front}\) = Acceleration of the truck ahead (m/s²).
- \(0.5\) = Gain applied to the front truck's acceleration.

The additional acceleration information allows the follower to respond earlier to changes in the front truck's movement.

### 5.4 Controller Behaviour

- When the actual distance is greater than the desired distance, the distance error is positive and the controller tends to accelerate.
- When the actual distance is smaller than the desired distance, the distance error is negative and the controller tends to decelerate.
- When the front truck is moving slower, the relative-speed term reduces the acceleration command.
- In CACC mode, front truck acceleration provides additional information for the controller.

## 6. Acceleration Limits

The calculated acceleration command is restricted to prevent unrealistic acceleration and braking values.

| Parameter | Value |
|---|---:|
| Maximum acceleration | +2 m/s² |
| Maximum deceleration | -6 m/s² |

The acceleration command is limited using:

$$
a_{command} = \min(2,\max(-6,a))
$$

This ensures that:

- Acceleration does not exceed +2 m/s².
- Deceleration does not exceed the configured limit of -6 m/s².
- Values within the allowed range are used without modification.

These limits must be validated through implementation and testing.

## 7. Assumptions

The current controller design is based on the following assumptions:

1. Trucks travel on a straight road.
2. Trucks move forward and can accelerate or brake.
3. Radar measurements provide the distance and speed information needed by the follower.
4. Radar information is represented through the RoadState topic in the current simulation. A physical radar sensor is not modelled.
5. The follower reacts immediately to the calculated acceleration command. Real braking and actuation delays are not modelled.
6. All trucks are assumed to have the same braking capability.
7. V2V messages are expected approximately every 100 ms.
8. The desired distance is calculated using the current speed of the follower truck.

These assumptions simplify the control design and support initial implementation and testing.

## 8. Failure Handling

### 8.1 V2V Communication Failure

If no new valid V2V message is received for three consecutive control cycles (300 ms):

- The follower switches from CACC to ACC.
- The controller stops using the front truck's V2V acceleration information.
- The desired time gap increases from 0.8 seconds to 1.6 seconds.
- The follower continues driving using radar information.

When valid V2V messages return, the follower can switch back to CACC.

### 8.2 Radar Data Loss

If radar data becomes unavailable:

- The follower enters SafeStop behaviour.
- The follower applies maximum braking using the configured deceleration limit.
- The truck continues braking until it reaches a standstill.
- The controller must not continue normal distance control using the last available radar value.
- Other trucks should be notified about the emergency condition.

### 8.3 Emergency Braking

If the leader performs emergency braking:

- Emergency braking information is communicated through the EmergencyBrake topic.
- Follower trucks use the available emergency information to respond.
- The controller applies the configured acceleration limits.

## 9. Example Calculation

Consider a follower truck operating in CACC mode.

### Given values

| Parameter | Value |
|---|---:|
| Follower speed (`v_own`) | 20 m/s |
| Front truck speed (`v_front`) | 18 m/s |
| Actual distance (`d_real`) | 25 m |
| Time gap (`T_g`) | 0.8 s |
| Front truck acceleration (`a_front`) | -1 m/s² |

### Step 1: Calculate the desired distance

$$
d_{desired} = 5 + 0.8 \times 20
$$

$$
d_{desired} = 21 \text{ m}
$$

### Step 2: Calculate the distance error

$$
e = 25 - 21
$$

$$
e = 4 \text{ m}
$$

### Step 3: Calculate the acceleration

$$
a = 0.2e + 0.8(v_{front}-v_{own}) + 0.5a_{front}
$$

Substitute the values:

$$
a = 0.2(4) + 0.8(18-20) + 0.5(-1)
$$

$$
a = 0.8 - 1.6 - 0.5
$$

$$
a = -1.3 \text{ m/s}^2
$$

### Step 4: Apply acceleration limits

The calculated value is within the allowed range of -6 to +2 m/s².

Therefore:

$$
a_{command} = -1.3 \text{ m/s}^2
$$

### Result

The follower truck receives a deceleration command of -1.3 m/s².

Although the actual distance is greater than the desired distance, the front truck is moving slower and is also decelerating. These factors cause the controller to command braking.

## 10. Design Decisions

| Decision | Description | Reason |
|---|---|---|
| Speed-dependent gap | Desired distance depends on follower speed and time gap. | Provides a larger distance at higher speeds. |
| CACC time gap | 0.8 seconds. | Allows closer following when V2V information is available. |
| ACC time gap | 1.6 seconds. | Provides a larger following distance without V2V information. |
| Proportional distance controller | Uses distance error and relative speed. | Keeps the controller understandable and testable. |
| Front acceleration term | Included in CACC. | Allows the follower to use additional information from the front truck. |
| Acceleration limits | +2 m/s² and -6 m/s². | Restricts acceleration and braking commands. |
| Communication fallback | Switch to ACC after 300 ms without a new valid message. | Allows continued operation using radar information. |
| Radar failure response | Enter SafeStop. | Prevents normal driving without required distance information. |

## 11. Acceptance Criteria

The issue is considered complete when the following conditions are satisfied:

- [ ] Desired-gap formula is documented.
- [ ] CACC and ACC time gaps are documented.
- [ ] Acceleration formula is documented.
- [ ] Maximum acceleration and deceleration limits are documented.
- [ ] Controller assumptions are clearly described.
- [ ] Communication failure behaviour is explained.
- [ ] Radar failure behaviour is explained.
- [ ] The design is consistent with the project implementation.
- [ ] The pull request is reviewed and approved.
- [ ] The pull request is merged and project documentation is updated.

## 12. Related Documentation

- Main Control document: `docs/03-control-behaviour.md`
- Overall technical design: `docs/04-technical-design.md`
- State machine: `docs/diagrams/state_machine.drawio`
- Following activity: `docs/diagrams/activity_follow.drawio`
- Emergency activity: `docs/diagrams/activity_emergency.drawio`

## 13. Implementation and Review Record

This section will be updated when the design is reviewed and connected to the actual implementation.

| Item | Status |
|---|---|
| Design documentation | To be completed |
| Formula verification against code | Pending |
| Assumptions and failure review | Pending |
| Reviewer approval | Pending |
| Pull request merge | Pending |

