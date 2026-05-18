 
##  Real-Time Round-Robin Scheduler Analysis
 
### Overview
 
A Linux systems experiment that measures how the RR time quantum affects **preemption**, **context switching**, and **throughput** under CPU-bound vs I/O-bound workloads. Two C programs each `fork()` 8 child processes, all pinned to CPU core 0 under `SCHED_RR`, and the experiment is repeated across 5 different kernel time quanta.
 
### Programs
 
| Program | Workload | Source |
|---------|----------|--------|
| `cpu_bound_prog` | 8 children running `cpu_bound.h` task | Program A |
| `io_bound_prog`  | 8 children running `io_bound.h` task  | Program B |
 
### Metrics Collected (per quantum, per program)
 
- **Involuntary Context Switches** — aggregated across all 8 children
- **Voluntary Context Switches** — aggregated across all 8 children  
- **Total Elapsed Time** — measured by the parent process
Retrieved via:
```c
getrusage(RUSAGE_CHILDREN, &usage);
```
 
### Time Quanta Tested
 
| Quantum | Kernel Parameter |
|---------|-----------------|
| 2 ms    | `sched_rr_timeslice_ms = 2`   |
| 5 ms    | `sched_rr_timeslice_ms = 5`   |
| 20 ms   | `sched_rr_timeslice_ms = 20`  |
| 100 ms  | `sched_rr_timeslice_ms = 100` |
| 200 ms  | `sched_rr_timeslice_ms = 200` |

 
### Compile & Run
 
```bash
gcc -o cpu_bound_prog cpu_bound_prog.c
gcc -o io_bound_prog  io_bound_prog.c
 
# Run with SCHED_RR on core 0 (recommended priority: 10–50)
sudo taskset -c 0 chrt -r 20 ./cpu_bound_prog
sudo taskset -c 0 chrt -r 20 ./io_bound_prog
```
