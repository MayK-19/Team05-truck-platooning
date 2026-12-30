# Issue #17 – SafeStop Implementation

## 1. Objective

Implement SafeStop behaviour for a follower truck when valid radar data is lost.

The follower must activate SafeStop, apply braking and stop safely. Normal driving behaviour must remain unchanged when radar data is valid.

**Related requirements:** R9, R12

## 2. Implementation Overview

The implementation consists of three main components:

| Component | Responsibility |
|---|---|
| `Truck` | Simulates truck speed, position and acceleration. |
| `RadarSensor` | Simulates radar validity and measures distance and relative speed. |
| `DistanceController` | Detects radar failure and activates SafeStop. |

## 3. SafeStop Control Behaviour

The follower continuously checks radar validity inside its control loop.

### Normal Operation

When radar data is valid:
- SafeStop remains inactive.
- The existing normal-driving behaviour continues.
- The follower maintains its initial speed in the current basic simulation.

### Radar Failure

When radar data becomes invalid:
- SafeStop is activated.
- The controller commands a braking acceleration of -6 m/s².
- The follower gradually reduces its speed.
- The follower stops when its speed reaches zero.

SafeStop remains active even if radar validity is restored. Automatic recovery is not implemented.

## 4. Acceleration Limits – R9

The project specifies an acceleration range of:

- Minimum acceleration: -6 m/s²
- Maximum acceleration: +2 m/s²

The SafeStop controller uses -6 m/s² for braking, which is within the specified range.

## 5. Integrated Follower Control Loop

SafeStop is integrated into the follower control loop.

The control loop performs the following operations:

1. Check radar validity.
2. If radar is valid, continue normal-driving behaviour.
3. If radar is invalid, activate SafeStop.
4. Calculate the follower's acceleration command.
5. Apply the acceleration to the follower.
6. Update truck movement.
7. Repeat until the follower stops.

## 6. Testing and Simulation

The following tests and simulations were performed.

| Test | Description | Result |
|---|---|---|
| Test 1 | Normal operation with valid radar | Passed |
| Test 2 | SafeStop activation after radar failure | Passed |
| Test 3 | SafeStop remains active after radar recovery | Passed |
| Test 4 | Follower stops successfully | Passed |
| Integrated loop | Radar failure during continuous follower operation | Passed |
| Leader braking simulation | Leader brakes while follower activates SafeStop | Demonstrated |

### Integrated Loop Simulation Results

Initial conditions:
- Leader speed: 20 m/s
- Follower speed: 20 m/s
- Initial distance: 25 m
- Time step: 0.1 seconds

Observed behaviour:
- Radar remains valid during the first 0.5 seconds.
- Radar failure occurs at 0.6 seconds.
- SafeStop activates immediately after radar failure.
- Follower braking acceleration: -6 m/s².
- Follower reaches zero speed at approximately 3.9 seconds.

The simulation confirms that SafeStop is activated within the integrated follower loop and that normal constant-speed behaviour is maintained before radar failure.

## 7. Files Implemented

| File | Purpose |
|---|---|
| `truck.h` | Truck class declaration |
| `truck.cpp` | Truck movement implementation |
| `radar_sensor.h` | Radar sensor declaration |
| `radar_sensor.cpp` | Radar sensor simulation |
| `distance_controller.h` | Distance controller declaration |
| `distance_controller.cpp` | SafeStop control implementation |
| `test_safestop.cpp` | SafeStop test cases |
| `Truck platooning - Distance Control.cpp` | Main program and simulations |

## 8. Limitations

- The current normal-driving simulation maintains constant speed; full ACC/CACC distance control is not part of this implementation.
- Radar failure is simulated by manually changing the radar status.
- SafeStop uses a fixed braking acceleration of -6 m/s².
- Automatic SafeStop recovery is not implemented.
- This is a simplified software simulation, not a validated real-world vehicle safety system.

## 9. Conclusion

SafeStop behaviour has been implemented and integrated into the follower control loop.

The implementation demonstrates radar failure detection, SafeStop activation, braking and follower stopping. Normal constant-speed operation remains unchanged while radar data is valid.

The implementation addresses the two acceptance criteria of Issue #17. Pull request review and merging remain part of the Definition of Done.
