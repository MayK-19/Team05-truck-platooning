# Issue #12 – Control Behaviour Design

## 1. Issue Information

| Field | Details |
|---|---|
| Issue | #12 – Control Behaviour Design |
| Phase | Phase 4 – Technical Design and Decisions |
| Sprint | Sprint 2 |git checkout deepa/12-control-behaviour-design
| Owner | Deepa Halapeti |
| Reviewer | Prasad Hule |
| Priority | High |
| Requirements | R3, R4, R9 |
| Main document | `docs/03-control-behaviour.md` |
| Technical design | `docs/04-technical-design.md` |

## 2. Objective

The objective of this issue is to design a distance controller that can be clearly explained, implemented and tested.

The controller is responsible for maintaining the desired following distance between a follower truck and the truck directly ahead of it.

The design describes:

- Desired following distance calculation.
- CACC and ACC operating modes.
- Distance error calculation.
- Acceleration and deceleration calculation.
- Acceleration limits.
- Controller assumptions.
- Expected behaviour during communication and sensor failures.

## 3. Control Behaviour Overview

The leader truck is controlled by a human driver, while the follower trucks use an automated distance controller.

The follower uses radar information to obtain the distance and speed of the truck ahead. Vehicle-to-Vehicle (V2V) communication provides additional information, including the front truck's acceleration.

The controller calculates the desired following distance based on the follower's current speed and the selected time gap. It then compares the actual distance with the desired distance and calculates the required acceleration or deceleration.

The controller operates in two modes:

- **Cooperative Adaptive Cruise Control (CACC):** Uses radar information and valid V2V communication.
- **Adaptive Cruise Control (ACC):** Uses radar information when V2V communication is unavailable and maintains a larger following distance.

If no new valid V2V message is received for three consecutive control cycles (300 ms), the follower switches from CACC to ACC.

If radar information becomes unavailable, the follower enters SafeStop behaviour.

## 4. Desired Following Distance

### 4.1 Formula

The desired distance between the follower truck and the truck ahead depends on the follower's current speed and the selected time gap.

\[
d_{desired}=d_{base}+(T_g \times v_{own})
\]

Where:

| Variable | Description | Unit |
|---|---|---|
| \(d_{desired}\) | Desired following distance | m |
| \(d_{base}\) | Base distance (5) | m |
| \(T_g\) | Selected time gap | s |
| \(v_{own}\) | Current speed of the follower truck | m/s |

### 4.2 Time Gap Values

The system uses different time gaps depending on the operating mode.

| Control mode | Time gap |
|---|---:|
| CACC | 0.8 s |
| ACC | 1.6 s |

CACC uses a smaller time gap because additional information is available through V2V communication. ACC uses a larger time gap when the follower relies on radar information alone.

### 4.3 Example Calculation

Assume the follower truck is travelling at 20 m/s (72 km/h).

**CACC mode:**

\[
d_{desired}=5+(0.8 \times 20)
\]

\[
d_{desired}=21\,m
\]

**ACC mode:**

\[
d_{desired}=5+(1.6 \times 20)
\]

\[
d_{desired}=37\,m
\]

Therefore, at 20 m/s, the desired following distance is 21 m in CACC mode and 37 m in ACC mode.

### 4.4 Minimum Distance Constraint (R4)

The system defines 3 m as the minimum permitted distance between consecutive trucks.

This is a separate constraint from the 5 m base distance used in the desired-gap formula.

If the measured distance approaches or falls below the minimum permitted distance, the controller must respond by reducing acceleration or applying braking.

The 3 m value is a design constraint; it should not be interpreted as a guarantee that the actual distance can never fall below 3 m under every braking, sensor or communication failure condition.

**Related requirements:** R3, R4, R7.

## 5. CACC and ACC Operating Modes

### 5.1 CACC Mode

CACC mode is used when the follower receives valid and updated V2V messages from the truck ahead.

In this mode:

- Radar provides the measured distance to the front truck.
- V2V messages provide additional information, including front truck acceleration.
- The desired time gap is 0.8 seconds.
- The controller uses distance error, relative speed and front truck acceleration to calculate the required acceleration.

### 5.2 ACC Mode

ACC mode is activated when no new valid V2V message is received for three consecutive control cycles (300 ms).

In this mode:

- The follower relies on radar information.
- The desired time gap increases to 1.6 seconds.
- The controller uses distance error and relative speed to calculate the required acceleration.
- Front truck acceleration from V2V communication is not used for normal following control.

### 5.3 Switching Between Modes

| Condition | Operating mode | Time gap |
|---|---|---:|
| Valid and updated V2V messages available | CACC | 0.8 s |
| No valid V2V message for 300 ms | ACC | 1.6 s |
| Valid V2V messages received again | CACC | 0.8 s |

When communication is lost, the follower switches from CACC to ACC and increases its desired following distance.

When valid V2V communication is restored, the follower can return to CACC mode.

The transition between the two time gaps may cause a sudden change in the desired following distance. This behaviour should be considered during controller validation.

**Related requirements:** R3, R5, R6, R7.

## 6. Distance Error and Acceleration Calculation

### 6.1 Distance Error

The controller compares the actual distance with the desired distance.

\[
e=d_{real}-d_{desired}
\]

Where:

| Variable | Description |
|---|---|
| \(e\) | Distance error (m) |
| \(d_{real}\) | Actual distance between trucks (m) |
| \(d_{desired}\) | Desired distance between trucks (m) |

The distance error determines whether the follower is closer to or farther from the front truck than the desired distance.

### 6.2 ACC Acceleration Formula

In ACC mode, the acceleration command is calculated using the distance error and relative speed.

\[
a=0.2e+0.8(v_{front}-v_{own})
\]

Where:

| Variable | Description |
|---|---|
| \(a\) | Calculated acceleration command (m/s²) |
| \(e\) | Distance error (m) |
| \(v_{front}\) | Speed of the truck ahead (m/s) |
| \(v_{own}\) | Speed of the follower truck (m/s) |
| 0.2 | Distance-error gain |
| 0.8 | Relative-speed gain |

### 6.3 CACC Acceleration Formula

In CACC mode, the acceleration of the front truck is also considered.

\[
a=0.2e+0.8(v_{front}-v_{own})+0.5a_{front}
\]

Where:

- \(a_{front}\) = Acceleration of the truck ahead (m/s²).
- 0.5 = Gain applied to the front truck's acceleration.

The additional acceleration information allows the follower to respond earlier to changes in the front truck's movement.

### 6.4 Controller Behaviour

- When the actual distance is greater than the desired distance, the distance error is positive and the controller tends to accelerate.
- When the actual distance is smaller than the desired distance, the distance error is negative and the controller tends to decelerate.
- When the front truck is moving slower, the relative-speed term reduces the acceleration command.
- In CACC mode, front truck acceleration provides additional information for the controller.

The gains 0.2, 0.8 and 0.5 are initial controller design parameters. Their suitability must be evaluated through simulation and testing. They are not claimed to be optimal values.

## 7. Acceleration and Deceleration Limits (R9)

The calculated acceleration command is restricted to prevent unrealistic acceleration and braking values.

| Parameter | Value |
|---|---:|
| Maximum acceleration | +2 m/s² |
| Maximum deceleration | -6 m/s² |

The acceleration command is limited using:

\[
a_{command}=\min(2,\max(-6,a))
\]

This ensures that:

- Acceleration does not exceed +2 m/s².
- Deceleration does not exceed the configured limit of -6 m/s².
- Values within the allowed range are used without modification.

These limits must be verified against the controller implementation and through testing.

**Related requirement:** R9.

## 8. Assumptions

The current controller design is based on the following assumptions:

1. Trucks travel on a straight road.
2. Trucks move forward and can accelerate or brake.
3. Radar measurements provide the distance and speed information needed by the follower.
4. Radar information is represented through the RoadState topic in the current simulation. A physical radar sensor is not modelled.
5. The follower reacts immediately to the calculated acceleration command. Real braking and actuation delays are not modelled.
6. All trucks are assumed to have the same braking capability.
7. V2V messages are expected approximately every 100 ms.
8. The desired distance is calculated using the current speed of the follower truck.
9. Truck length is not separately modelled in the distance calculation.

These assumptions simplify the control design and support initial implementation and testing. They also limit how directly the simulation results can be applied to real vehicles.

## 9. Failure Handling

### 9.1 V2V Communication Failure

If no new valid V2V message is received for three consecutive control cycles (300 ms):

- The follower switches from CACC to ACC.
- The controller stops using the front truck's V2V acceleration information.
- The desired time gap increases from 0.8 seconds to 1.6 seconds.
- The follower continues normal following using radar information.

When valid V2V messages return, the follower can switch back to CACC.

### 9.2 Radar Data Loss

If radar data becomes unavailable:

- The follower enters SafeStop behaviour.
- The follower applies maximum braking using the configured deceleration limit.
- The truck continues braking until it reaches a standstill.
- The controller must not continue normal distance control using the last available radar value.
- Other trucks should be notified about the emergency condition.

SafeStop behaviour must be verified separately against its implementation.

### 9.3 Emergency Braking

If the leader performs emergency braking:

- Emergency braking information is communicated through the EmergencyBrake topic.
- Follower trucks use the available emergency information to respond.
- The controller applies the configured acceleration limits.

The emergency response should be tested to ensure that followers react to the received information.

## 10. Example Controller Calculation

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

\[
d_{desired}=5+(0.8 \times 20)
\]

\[
d_{desired}=21\,m
\]

### Step 2: Calculate the distance error

\[
e=25-21
\]

\[
e=4\,m
\]

### Step 3: Calculate the acceleration

\[
a=0.2e+0.8(v_{front}-v_{own})+0.5a_{front}
\]

Substitute the values:

\[
a=0.2(4)+0.8(18-20)+0.5(-1)
\]

\[
a=0.8-1.6-0.5
\]

\[
a=-1.3\,m/s^2
\]

### Step 4: Apply acceleration limits

The calculated acceleration is within the allowed range of -6 to +2 m/s².

Therefore:

\[
a_{command}=-1.3\,m/s^2
\]

### Result

The follower truck receives a deceleration command of -1.3 m/s².

Although the actual distance is greater than the desired distance, the front truck is moving slower and is also decelerating. These factors cause the controller to command braking.

## 11. Design Decisions and Limitations

### 11.1 Design Decisions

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

### 11.2 Design Limitations and Open Points

The following points require further validation:

1. **Minimum distance:** The 3 m constraint does not by itself guarantee that the actual distance will never fall below 3 m during sudden braking or failures.
2. **Mode transition:** Switching from a 0.8-second to a 1.6-second time gap can cause a sudden change in desired distance.
3. **Sensor data age:** Delayed or outdated radar information can affect the controller's response.
4. **Controller gains:** The selected gains require further validation through simulation.
5. **Braking delay:** The current design does not fully model real braking and actuation delays.
6. **String stability:** The controller design alone does not prove that disturbances will not amplify from one truck to another. This requires separate testing.

These limitations should be considered during later implementation and validation activities.
