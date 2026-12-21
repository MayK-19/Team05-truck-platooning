# Implementation notes and design-to-code mapping

Issue #24 maps the responsibilities in [the follower architecture](https://github.com/MayK-19/Team05-truck-platooning/pull/61) to source files. This draft records what is visible in the historical baseline and DDS prototype. Once the implementation branches merge, update the source links and check each mapping against the accepted code.

| Reference | What it contains |
|---|---|
| [Sprint 1 baseline](https://github.com/MayK-19/Team05-truck-platooning/tree/f1b768124211f0098d8ffa8052ca17a0904ca20d/src) | The shared truck logic, Pthreads simulation and OpenMP benchmark |
| [DDS prototype](https://github.com/MayK-19/Team05-truck-platooning/tree/a1b2e259877fc73611acb4e28d8fb8c6e2b03042/src) | One process per truck, periodic updates, simulated radar and link-loss handling |

## Follower controller

The code identifiers in the table refer to the DDS prototype. The baseline uses the same `desired_gap()`, `control()` and `move_truck()` responsibilities in its own copy of `platoon.h`.

| Block | Where to find it | Scope and follow-up |
|---|---|---|
| B01 V2V interface | [`platoon_dds.c` setup](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon_dds.c#L61-L88) and [`platoon_msgs.idl`](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon_msgs.idl) | Creates readers and writers for `WirelessMsg` and `RoadState`. The latter carries simulator data used as a radar proxy. Follow #15 and #21 for the integrated version. |
| B02 Predecessor message monitor | [`platoon_dds.c` receive loop](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon_dds.c#L143-L154) and `LinkMonitor` / `link_update()` in `platoon.h` | Filters samples by predecessor ID and increasing sequence number. Freshness uses three missed local cycles. Compare with the 300 ms requirement in #59 when #16 and #21 land. |
| B03 Driving update publisher | [`platoon_dds.c` publication and cycle timing](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon_dds.c#L182-L201) | Sends ID, sequence and acceleration in `WirelessMsg`. The prototype withholds the write during its link-loss interval. The cycle target is 100 ms. Timing and the control deadline need evidence under #25 and #28. |
| B04 Membership manager | Open in #22 | The prototype assigns truck IDs at startup and selects predecessor `id - 1`. There is no leader approval exchange for join or leave. |
| B05 Radar interface | [`platoon_dds.c` RoadState input](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon_dds.c#L156-L172) | Reads the predecessor's simulated position and speed and derives the gap. `RoadState` has no timestamp or sequence field. Incoming samples are counted as present, which does not establish their age. |
| B06 Own-speed interface | `me.speed` in the follower loop and `Truck.speed` in `platoon.h` | Reads the simulated vehicle's local speed. |
| B07 Safety supervisor | [`platoon_dds.c` radar-loss branch](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon_dds.c#L167-L176) | Three cycles without a matching radar sample latch `safe_stop`. The loop selects maximum braking and skips gap control. Final detection and restart rules are to be checked with #9 and #17. |
| B08 Mode manager | `connected` from `link_update()` and the separate `safe_stop` branch in `platoon_dds.c` | A new predecessor update restores the connected flag. The SafeStop latch still takes priority. |
| B09 Gap policy | [`desired_gap()` in `platoon.h`](https://github.com/MayK-19/Team05-truck-platooning/blob/a1b2e25/src/platoon.h) | Computes 5 m plus speed times the time gap. The historical gaps are 0.8 s for CACC and 1.6 s for ACC. Accepted tuning is tracked in #12. |
| B10 Distance controller | `control()` in `platoon.h` | Uses gap error and relative speed, adding predecessor acceleration when connected. The onboard context in #60 treats the vehicle model separately. |
| B11 Command limiter | `control()` and `move_truck()` in `platoon.h`, plus `MAX_BRAKE` on SafeStop in the DDS loop | Normal requests are clamped to −6 to +2 m/s². SafeStop directly applies the lower limit. The resulting command feeds the simulated vehicle dynamics. |
| B12 Emergency notification handler | Open in #23 | The leader's scripted braking changes acceleration, which may appear in routine updates. The prototype IDL defines no separate emergency event addressed to all followers. |

## Baseline implementation notes

- **Pthreads and R10.** [`platoon_threads.c`](https://github.com/MayK-19/Team05-truck-platooning/blob/f1b768124211f0098d8ffa8052ca17a0904ca20d/src/platoon_threads.c) uses one thread per truck and a shared mutex around updates and monitor reads. Review the updated shared state in #18 and record the race and snapshot checks in #34.
- **OpenMP and R11.** [`platoon_openmp.c`](https://github.com/MayK-19/Team05-truck-platooning/blob/f1b768124211f0098d8ffa8052ca17a0904ca20d/src/platoon_openmp.c) reads the old truck array, writes each new state separately, and reduces minimum gap and sum of speeds. Comparing the aggregate values alone cannot verify each truck's trajectory. Map the per-truck comparison and its numerical tolerance to #19.
- **Reference scenario.** The DDS prototype uses a scripted driver input and loss window. In the proposed four-truck scenario, S3 exercises missing V2V while radar remains usable and S6 independently removes radar input. Track evidence for each scenario once the integrated test environment is available.

**Review with Prasad:** confirm the timing and baseline mappings. Replace the prototype references as the implementation PRs merge and record the final commit for each block. This table is based on source inspection. Test results belong with the verification work.
