# Concurrency, synchronization and performance (DPS Task 3)

## Idea: logic first, threads second

- `platoon.h` contains the truck logic. It knows nothing about threads or the network.
- `platoon_threads.c` runs this logic with **one thread per truck** inside one program.
- `platoon_openmp.c` runs the same logic for **many trucks in a parallel loop**.
- `platoon_dds.c` runs the same logic with **one program per truck**, talking over DDS. See [communication.md](communication.md).

| | Pthreads | DDS | OpenMP |
|---|---|---|---|
| One truck is | a thread | a program (process) | one loop pass |
| Trucks share | memory (needs a mutex) | nothing, only messages | old/new arrays |
| Needs a lock? | yes, one mutex | no | no |
| Good for | learning threads and locks | the real platoon idea | speed test with many trucks |

## Pthreads: threads and timing

Every truck thread is `truck_thread`. Each cycle it calls `leader_step()` or `follower_step()`.

| Task | Thread | Period (= deadline) |
|---|---|---|
| Leader drives and sends | `truck_thread` with id 0 | 100 ms |
| Follower receives, decides, drives | `truck_thread` with id 1, 2 | 100 ms |
| Monitor prints the platoon | `main` | 500 ms |

Start: `pthread_create`. Stop: `main` sets `running = 0`, then `pthread_join`.

Timing analysis is planned: measure the longest execution time of each task, then check the schedule with Rate Monotonic Scheduling (RMS).

## Shared data and synchronization

Shared: `truck[]`, `message[]`, `connected[]`, `smallest_gap`, `running`.

**Race condition example:** without a lock, the monitor could print the new position of one truck and the old position of the next one. The distance would be wrong.

**Our solution:** one mutex. A thread locks it, does its whole step, unlocks it, and sleeps **without** the lock.

| Mechanism | Good | Bad | Do we use it? |
|---|---|---|---|
| One mutex | simple, monitor sees one moment | trucks cannot calculate at the same time | Yes (Pthreads) |
| One mutex per truck | more parallel | harder, risk of deadlock | No, not needed for 3 trucks |
| Barrier | all trucks do the same step together | one slow truck delays all; real trucks do not wait | Only the built-in one in OpenMP |
| Reduction | fast way to combine values (min, sum) | cannot protect other shared data | Yes (OpenMP) |

## OpenMP

Each step, one loop updates all followers.

- Each truck reads **old** values and writes only **its own new** values, so no mutex is needed.
- `reduction(min:smallest)` finds the smallest distance.
- `reduction(+:speed_sum)` adds the speeds for the average.
- At the end of the loop all threads wait for each other. Then the old and new arrays are swapped.

The trucks here are only a load for a speed test. A real platoon has 2 to 5 trucks, which is too small to gain anything.

## First measurement

Intel i5-11400H (6 cores, 12 hardware threads), WSL Ubuntu, gcc 15.2 with `-O2`, 100 000 trucks, 1000 steps, middle value of 5 runs.

| Threads | Time | Speedup |
|---|---|---|
| 1 | 0.40 s | 1.0 |
| 2 | 0.24 s | 1.7 |
| 4 | 0.20 s | 2.1 |
| 8 | 0.14 s | 2.8 |

Smallest distance and average speed were the same for all thread counts. The times change quite a lot between runs.

**Why is 8 threads not 8 times faster?** Only 6 real cores, threads must wait for each other after every step, they share memory, and some work stays sequential. Amdahl's law: speedup = 1 / ((1 - p) + p / n), where p is the parallel part and n the number of threads.

## Pthreads or OpenMP?

| | Pthreads | OpenMP |
|---|---|---|
| Best for | different tasks that run all the time | the same work on many items |
| Effort | more code, we control everything | a few `#pragma` lines |
| Our use | one thread per truck | update of many trucks |

## Shared memory is not distributed

Our Pthreads trucks share memory and run in one program. Real trucks have their own computer, memory and clock, and can only exchange messages. That is why we also have the DDS version: **one process per truck, no shared memory, no mutex.** Each process only has its own data and what DDS delivers.

Synchronization is then not done with a lock but with the data itself:
- A follower **waits** at the start until the first data of the front truck arrives, and the leader waits until a truck behind it is connected. So the trucks start together.
- The message number (`seq`) tells which message is newer.
- DDS keeps only the newest value (history keep-last 1), so a slow follower never works through a queue of old data.

## Limits

- `usleep` is not exact, so the Pthreads period is a little longer than 100 ms. The DDS version uses an absolute-time sleep and does not drift.
- Thread order can change, so Pthreads results differ slightly between runs. The DDS runs also differ slightly, because the 3 programs do not start at exactly the same moment.
