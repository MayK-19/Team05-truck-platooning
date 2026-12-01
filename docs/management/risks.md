# Risks and Open Issues

| ID | Risk / open issue | Next step | Owner |
|---|---|---|---|
| R1 | Stability cannot be proven formally in time | Simulation of leader braking with link loss, written assumptions | M2 |
| R2 | Threads in one process are not a genuinely distributed system | Channel simulation, explain the difference, UDP later | M1, M3 |
| R3 | ESE-only member depends on inputs from the others | Short sync at start and end of each work block, review ring | M5 |
| R4 | Expected depth of hardware mapping unclear (no physical prototype planned) | Ask stakeholders. Paper mapping, optionally Tinkercad | M3 |
| R5 | WCET method not decided | Measure on the development machine first | M3 |
| R6 | Parameters (300 ms, gains) are untested | Validate in simulation | M2, M4 |
| R7 | Leader failure and security not specified | Out of scope for now, document | M1 |

## Questions for the stakeholders
1. Is a documented or virtual (Tinkercad) hardware mapping enough for ESE Task 2?
2. How strict is the expected stability argument?
3. Is an in-process channel simulation acceptable for the DPS part?
