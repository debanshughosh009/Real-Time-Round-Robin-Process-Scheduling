// io_program.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <time.h>

#define NUM_CHILDREN 8

// Simulated I/O-bound work
void io_task() {
    for (int i = 0; i < 100; i++) {
        usleep(10000); // sleep = I/O wait
    }
}

int main() {
    struct timespec start, end;
    struct rusage usage;

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < NUM_CHILDREN; i++) {
        pid_t pid = fork();

        if (pid == 0) {
            io_task();
            exit(0);
        }
    }

    for (int i = 0; i < NUM_CHILDREN; i++) {
        wait(NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    getrusage(RUSAGE_CHILDREN, &usage);

    double elapsed = (end.tv_sec - start.tv_sec) +
                     (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("IO-BOUND RESULTS:\n");
    printf("Involuntary Context Switches: %ld\n", usage.ru_nivcsw);
    printf("Voluntary Context Switches: %ld\n", usage.ru_nvcsw);
    printf("Total Time: %.2f sec\n", elapsed);

    return 0;
}