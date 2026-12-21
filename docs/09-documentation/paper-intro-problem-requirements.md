# IEEE paper draft — Introduction, problem statement, and requirements

**Section author:** Danial Rafiee
**Review:** Issue #45, Prasad Hule

## I. Introduction

Truck platooning coordinates the longitudinal motion of a lead truck and one or more following trucks. Track experiments have shown fuel savings at particular speeds, vehicle weights, and following distances [1]. For an embedded controller, the distance between vehicles also determines how much time a follower has to respond when the truck ahead slows down. Coordination therefore depends on two inputs: local measurements of the gap and relative motion, and vehicle-to-vehicle (V2V) updates about the preceding truck's acceleration. Delayed or missing updates can change which inputs the controller can use.

This project studies that problem in a straight-road simulation with a human-driven leader in the system model and automatic longitudinal control on the followers. The reference scenario has four trucks, and the planned verification range is two to five trucks [2], [3]. The shared project covers both the Embedded Software Engineering and Distributed Systems perspectives. The embedded work specifies follower behaviour, timing constraints, failure responses, and verification criteria. The distributed work studies message exchange between trucks and parallel execution in the simulation. The evaluation uses control and communication traces, including gap, commanded acceleration, message timing, and mode changes.

## II. Problem Statement and System Boundary

Consider the controller on the third truck, T3, in a four-truck platoon. T1 is the leader and takes input from its driver. T3 observes T2, its immediate predecessor, through simulated radar and receives T2's routine acceleration updates. T3 also publishes its own acceleration so it can serve as T4's predecessor. Membership decisions and emergency notifications have a different source: T1 handles join and leave requests and notifies the followers when it initiates emergency braking [3], [4].

The system boundary is the onboard platooning controller of one follower. Within this boundary, the controller validates incoming data, checks message freshness, selects the mode, computes the following gap target, and issues a bounded longitudinal command. Simulated radar, the own-speed sensor, vehicle dynamics, and the other trucks are outside the controller. The project models longitudinal motion on a straight road. In the historical DDS prototype, predecessor position and speed serve as a proxy for radar input [5]. The test design needs independently controllable V2V and radar fault inputs so that the two failure responses can be observed separately [3], [4].

During cooperative adaptive cruise control (CACC), the follower uses local measurements and valid V2V updates. If updates stop for 300 ms while radar remains usable, the controller changes to adaptive cruise control (ACC), drops the V2V acceleration input, and selects a larger following time gap. A valid update permits a return to CACC while radar is usable. If radar loss is detected during following, the controller enters SafeStop and applies maximum configured braking until the truck is stationary [2]. The design has to keep these transitions consistent across the requirements, the state model, and the simulation.

## III. Requirements and Verification Criteria

The following target is calculated using the follower's own speed:

$$
d_{\mathrm{target}} = d_0 + T v_{\mathrm{own}},
\qquad d_0 = 5\,\mathrm{m}.
\tag{1}
$$

Here, $T$ is the configured time gap in seconds and $v_{\mathrm{own}}$ is the follower's speed in metres per second. The target grows with speed. ACC uses a larger $T$ than CACC. The 3 m minimum in R4 is an acceptance criterion on the measured gap during specified runs. The 0.8 s CACC and 1.6 s ACC values are initial test settings, subject to controller tuning [2], [6].

**TABLE I. SYSTEM REQUIREMENTS AND PLANNED VERIFICATION**

| ID | Requirement | Planned evidence |
|---|---|---|
| R1 | Accept driving input for the leader and control each follower's longitudinal acceleration automatically. | Vary leader input in the four-truck run and record follower responses. |
| R2 | Support two to five trucks, including the leader. | Run each size and verify predecessor selection. |
| R3 | Regulate the following gap to (1) in steady driving. | Compare measured and target gaps after settling. |
| R4 | Maintain an adjacent gap of at least 3 m in the specified driving scenarios. | Record the minimum gap for every adjacent pair. |
| R5 | Publish truck ID, sequence number, and acceleration once per 100 ms control cycle. Complete the control step within 100 ms of release. | Record release, publication, and completion times. |
| R6 | Accept routine acceleration only from the current predecessor with a newer sequence number. Ignored samples leave the accepted input and freshness timer unchanged. | Inject duplicate, older, and wrong-sender updates. |
| R7 | With usable radar, enter ACC after 300 ms without a valid update, drop V2V acceleration, and increase the time gap. Resume CACC on the next valid update while radar remains usable. | Record input, mode, and time at loss and recovery. |
| R8 | Change membership after the leader accepts a join or leave request. | Compare membership after acceptance, rejection, and while pending. |
| R9 | Bound commanded acceleration to the inclusive range −6 to +2 m/s². | Check requests above, below, and inside the limits. |
| R10 | Prevent data races in the threaded simulation and report coherent monitor snapshots. | Inspect shared-state access and run a race detector. |
| R11 | Produce equivalent truck positions and speeds with single-threaded and multithreaded OpenMP runs using identical inputs. | Compare truck states at matching steps within the documented tolerance. |
| R12 | On detected radar loss, enter SafeStop, discontinue gap control based on the last radar value, and command maximum braking within R9 until stationary. | Suppress radar in CACC and ACC, with and without V2V. |
| R13 | In the five-truck braking scenario, the peak absolute gap error shall not grow from one follower to the next. | Compare adjacent followers over the same observation window. |
| R14 | Notify every follower when the leader initiates emergency braking. | Check all receipts and compare the largest delay with the agreed limit. |

Table I condenses the project's requirement set [2]. The verification matrix [7] records separate entries for local evidence and integrated scenario results. The historical baseline and DDS function checks cover parts of the requirements. The system-level results are still pending. Before scoring the corresponding cases, the team needs a steady-state tracking tolerance and settling window for R3, a radar-loss detection policy for R12, and an emergency notification time limit for R14.

## References

[1] M. P. Lammert, A. Duran, J. Diez, K. Burton, and A. Nicholson, “Effect of platooning on fuel consumption of Class 8 vehicles over a range of speeds, following distances, and mass,” *SAE International Journal of Commercial Vehicles*, vol. 7, no. 2, pp. 626–639, 2014, doi: [10.4271/2014-01-2438](https://doi.org/10.4271/2014-01-2438).

[2] Team 05, “Phase 2 – Requirements and system analysis,” [project repository, revision f45c3ee](https://github.com/MayK-19/Team05-truck-platooning/blob/f45c3ee47327b360e957d238049be908d26852a4/docs/02-requirements.md).

[3] Team 05, “System boundary, use cases and operating scenarios,” [project repository, revision 787c251](https://github.com/MayK-19/Team05-truck-platooning/blob/787c2512eaff183af46d725f073f3e11586f5730/docs/02-system-context.md).

[4] Team 05, “Phase 3 – Follower architecture,” [project repository, revision 9349335](https://github.com/MayK-19/Team05-truck-platooning/blob/934933525acaf7e03b22591f4ef65e092887be60/docs/03-architecture-behaviour.md).

[5] Team 05, “DDS platooning prototype,” [project repository, revision a1b2e25](https://github.com/MayK-19/Team05-truck-platooning/tree/a1b2e259877fc73611acb4e28d8fb8c6e2b03042/src).

[6] Team 05, “Phase 3 – Follower internal design and constraints,” [project repository, revision fc00371](https://github.com/MayK-19/Team05-truck-platooning/blob/fc003719b51a19edc299980433c10422eeecebaf/docs/03-follower-internal-design.md).

[7] Team 05, “Phase 8 – Requirement-to-test traceability,” [project repository, revision b4f173e](https://github.com/MayK-19/Team05-truck-platooning/blob/b4f173e9451ead6deb45323fcf889005f1ff6a01/docs/08-requirement-traceability.md).
