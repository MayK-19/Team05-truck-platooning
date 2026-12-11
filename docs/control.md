# Distance control (DPS Task 2)

Code: [src/platoon.h](../src/platoon.h). State machine: [communication.md](communication.md#truck-state-machine).

## 1. How big should the distance be?

```
desired distance = 5 m + time gap × own speed
```

| Mode | Uses | Time gap | Distance at 20 m/s (72 km/h) |
|---|---|---|---|
| CACC | radar + messages | 0.8 s | 21 m |
| ACC | radar only | 1.6 s | 37 m |

**Why not a fixed distance?** 10 m may be fine when driving slowly but is too short at high speed.

## 2. How much to accelerate or brake?

```
error = real distance - desired distance
a     = 0.2 × error + 0.8 × (front speed - own speed)
a     = a + 0.5 × front acceleration      (only in CACC)
a is limited to between -6 and +2 m/s²
```

- Too far away → speed up. Too close → brake.
- The front truck is slower → brake.
- In CACC we know that the front truck brakes before the speed changes much.

**Alternative:** more advanced controllers (for example model predictive control). We chose this one because we can understand and test it.

## Assumptions

- Straight road, only forward driving and braking.
- The radar is exact. Truck length is not modelled.
- A truck reacts at once (no brake delay).
- All trucks can brake equally well.

## Failures

| Failure | Reaction | In code? |
|---|---|---|
| Messages lost | ACC, bigger distance | Yes |
| Radar fails (in the DDS version: no `RoadState` for 300 ms) | Safe stop: maximum braking until standing. Telling the other trucks is planned | Partly |
| Emergency braking of the leader | Emergency message to all | Planned |

## Is it safe and stable?

**Tested:** 3 trucks, link broken from 4 s to 7 s, leader brakes with 3 m/s² from 5 s to 7 s. In our runs the smallest distance was about 16 to 17 m (limit: 3 m). This is true for the Pthreads version (16.1 m) and for the DDS version with 3 separate programs (17.0 m and 17.4 m for truck 1 and 2, one run each).

**Note for the DDS version:** the follower measures the gap from the last `RoadState` it received, which can be up to 100 ms old. So the gap it prints and uses can be up to about 2 m bigger than the real one at 20 m/s. A real radar does not have this delay. The 3 m limit still has a large margin, but this should be checked in the tests.

**Not shown yet:**
- String stability: the error must not grow from truck to truck. We will test this with 5 trucks.
- Hard emergency braking.
- When the mode changes to ACC, the desired distance jumps from small to large, so the follower brakes suddenly. We may change the time gap slowly instead.
