# OpenMP speed-up and scaling

Issue #26, requirement R11 (draft in pull request #59). Measured on 21 December 2026.

**Result:** on 4 CPUs, the OpenMP loop with 100 000 trucks runs about 4 times faster with 4 threads than with 1. With 8 threads it is slower than with 4, because this machine has only 4 CPUs. For a real platoon of 5 trucks, OpenMP makes the program slower. The truck states are identical for all thread counts.

## What was measured

The code is the Sprint 1 baseline (tag `baseline-sprint1`, files `src/platoon.h` and `src/platoon_openmp.c`). In every time step, one parallel loop updates all followers. Each truck reads old values and writes only its own new values. Two reductions combine the smallest gap and the sum of the speeds.

| Item | Value |
|---|---|
| Machine | Cloud virtual machine, Intel Xeon 2.10 GHz, **4 CPUs**, 1 hardware thread per core as reported by the VM, 2 MiB L2 cache per core |
| Compiler | gcc 13.3.0, `-O2 -fopenmp` |
| Repeats | 10 per thread count, the tables show the median |
| OpenMP settings | default (no pinning, default schedule) |

There are two measurements:

1. **Baseline program, unchanged.** This gives the main table. It always runs 1, 2, 4 and 8 threads in this order.
2. **Benchmark** [`bench.c`](../tools/openmp_bench/bench.c). It uses the same loop, but the number of trucks can be chosen and the loop is timed separately. One warm-up is not counted, and the order of the thread counts changes in every repeat.

Raw data: [baseline.txt](data/26-openmp/baseline.txt), [timings.csv](data/26-openmp/timings.csv), [verify.txt](data/26-openmp/verify.txt), [machine.txt](data/26-openmp/machine.txt).

## Results for 1, 2, 4 and 8 threads

Baseline program, 100 000 trucks, 1000 steps:

| Threads | Median [s] | Min to max [s] | Speed-up | Efficiency |
|---|---|---|---|---|
| 1 | 0.342 | 0.323 to 0.358 | 1.00 | 100 % |
| 2 | 0.188 | 0.178 to 0.200 | 1.82 | 91 % |
| 4 | 0.081 | 0.072 to 0.107 | 4.25 | 106 % |
| 8 | 0.199 | 0.168 to 0.227 | 1.72 | 21 % |

Speed-up is the time with 1 thread divided by the time with n threads. Efficiency is speed-up divided by n. The benchmark gives 1.92, 3.73 and 1.88 for the same size, so the speed-up with 4 threads is **about 3.7 to 4.3**, not exactly 4.25.

### Is the result the same? (R11)

The benchmark ran 1 thread and n threads side by side and compared position, speed and acceleration of all 100 000 trucks after each of the 1000 steps.

| Value | 2, 4 and 8 threads compared with 1 thread |
|---|---|
| State of every truck | identical in every bit |
| Smallest gap | identical |
| Average speed | differs by at most 4.9e-11 m/s |

The average speed differs because the threads add the numbers in another order, and floating point addition depends on the order. It is only an output and does not influence the trucks. R11 still needs an agreed tolerance. **Proposal for the team:** no difference for truck states, 1e-9 m/s for the average speed.

## Explanation with Amdahl's law

S(n) = 1 / ((1 - p) + p / n), where p is the part of the run time that can run in parallel.

p was measured with 1 thread, as time inside the parallel loop divided by total time. For 100 000 trucks **p = 0.9991**. The sequential rest is the setup of the start values, the leader step and the array swap.

| Threads | Limit by Amdahl | Measured, baseline | Measured, benchmark |
|---|---|---|---|
| 2 | 2.00 | 1.82 | 1.92 |
| 4 | 3.99 | 4.25 | 3.73 |
| 8 | 7.95, but 3.99 on 4 CPUs | 1.72 | 1.88 |

The sequential part is so small that it explains almost none of the loss. Amdahl's law leaves out three effects that matter here:

- **Synchronization costs time in every step.** All threads start together and wait at the end of the loop. With 5 trucks there is almost no work, so the step time is nearly only this cost: about 2 µs with 2 threads, 3 µs with 4 and 106 µs with 8.
- **8 threads share 4 CPUs.** At the end of each loop, a thread may wait for another one that has no CPU at that moment. That costs about 100 µs per step, which is about as long as the whole step takes with 4 threads. This measurement says nothing about a machine with 8 cores.
- **The cache helps with 4 threads.** The two arrays need 4.8 MB. This does not fit into the 2 MiB L2 cache of one core, but a quarter of it does. One thread needs 2.7 ns per truck with 10 000 trucks (0.48 MB) and 3.9 ns with 100 000. This can explain a speed-up above 4. It is our interpretation; cache misses were not measured.

## Platoon size

Benchmark, speed-up against 1 thread:

| Trucks | 1 thread, one step [µs] | 2 threads | 4 threads | 8 threads | p |
|---|---|---|---|---|---|
| 5 | 0.29 | 0.15 | 0.08 | below 0.01 | 0.890 |
| 1 000 | 2.81 | 0.86 | 0.74 | 0.03 | 0.986 |
| 10 000 | 27.1 | 1.51 | 2.02 | 0.23 | 0.998 |
| 100 000 | 391 | 1.92 | 3.73 | 1.88 | 0.999 |
| 1 000 000 | 7 265 | 3.33 | 6.19 | 4.35 | 0.998 |

- OpenMP starts to help somewhere between 1 000 and 10 000 trucks. Below that, the synchronization costs more than the parallel work saves.
- **5 trucks:** one step takes 0.29 µs with 1 thread and 3.45 µs with 4. The cycle is 100 ms, so there is no need for more speed either. This supports draft decision D8 (branch `test`): OpenMP is only for the speed test with many trucks, not for the platoon itself.
- **1 000 000 trucks:** the speed-up is higher than the number of threads. The 1-thread time varied from 0.52 to 0.88 s, so this row is not reliable. We do not have a proven explanation and should not use 6.19 as a result.

## Compared with the Sprint 1 measurement

The Sprint 1 table (`docs/concurrency.md` in the tag) was measured on an Intel i5-11400H with 6 cores and 12 hardware threads. Its raw data is not in the repository.

| Threads | Sprint 1, i5-11400H | This measurement, 4 CPUs |
|---|---|---|
| 2 | 1.7 | 1.82 |
| 4 | 2.1 | 4.25 |
| 8 | 2.8 | 1.72 |

The machines, compilers and cache sizes are different, so the columns show how much the result depends on the hardware. They do not show that the code became faster; it is the same code.

## Limits

- The virtual machine shares its hardware with others. For one setting, the slowest run took up to 1.9 times as long as the fastest (4 threads, 1 000 trucks).
- 8 threads were only tested on 4 CPUs. The same script should run on a computer with at least 8 hardware threads.
- Only the default loop schedule was tested. All trucks need nearly the same work, so an equal split fits.
- These are average run times. They are no worst case times and prove no deadline (that is issue #25).

## Repeat the measurement

On Linux or WSL with `git`, `gcc` and `python3`. It takes about 1 to 2 minutes. Close other programs first.

```bash
git fetch --tags
bash tools/openmp_bench/run.sh my-results
```

The script takes the code from the tag and prints the tables. `src/` is not changed.


