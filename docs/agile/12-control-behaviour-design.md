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



