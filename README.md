A Linux systems experiment measuring the effect of RR time quantum on preemption and context switching under CPU-bound vs I/O-bound workloads.
Two C programs each fork() 8 child processes pinned to a single CPU core (taskset -c 0) under SCHED_RR real-time policy. Program A runs CPU-bound tasks; Program B runs I/O-bound tasks. The parent measures total elapsed time and aggregates voluntary/involuntary context switches across all children via getrusage(RUSAGE_CHILDREN, &usage).

