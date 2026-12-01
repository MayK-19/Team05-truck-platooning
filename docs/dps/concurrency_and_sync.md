# Concurrency and Synchronization: Initial Concept (DRAFT v0.1)

Owners: M3, M4. Status: first idea plus two small experiments in `src/`.

## Idea
Pure functional behaviour (control, state machine) is kept separate from the thread layer.

| Activity | Planned mechanism |
|---|---|
| Communication, control, sensor, monitor per truck | Pthreads (periodic activities) |
| Update of many trucks, smallest gap over all trucks | OpenMP loop with reduction |

## Shared data identified
Last received beacon, vehicle state, acceleration command, mode, stop flag. A mutex is planned for the compound data and an atomic for the stop flag. The monitor is to read a consistent snapshot.

## Shared memory vs. distributed
The first prototype is a shared-memory simulation. Distribution is emulated by a simulated channel. Separate processes with UDP are a possible next step.

## Hardware
Software simulation only. Mapping to prototype hardware is planned as a table, depth to be confirmed with the stakeholders.

## Open points
- Final split between processes and threads
- Measurement of sequential vs. Pthreads vs. OpenMP on a multi-core machine
- Check for race conditions (for example with ThreadSanitizer)
