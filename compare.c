#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h>
#include <sys/wait.h>
#include "compare.h"

#define WORKLOAD 100000000

// ---------------------- THREAD TASK ----------------------
void *thread_task(void *arg) {
    long i;
    for (i = 0; i < WORKLOAD; i++);
    return NULL;
}

// ---------------------- PROCESS TASK ----------------------
void process_task() {
    long i;
    for (i = 0; i < WORKLOAD; i++);
}

// ---------------------- COMPARISON ----------------------
void run_comparison() {

    struct timeval start, end;

    // -------- PROCESS --------
    gettimeofday(&start, NULL);

    pid_t pid = fork();
    if (pid == 0) {
        process_task();
        exit(0);
    } else {
        wait(NULL);
    }

    gettimeofday(&end, NULL);

    double process_time =
        (end.tv_sec - start.tv_sec) +
        (end.tv_usec - start.tv_usec) / 1000000.0;

    // -------- THREAD --------
    pthread_t tid;

    gettimeofday(&start, NULL);

    pthread_create(&tid, NULL, thread_task, NULL);
    pthread_join(tid, NULL);

    gettimeofday(&end, NULL);

    double thread_time =
        (end.tv_sec - start.tv_sec) +
        (end.tv_usec - start.tv_usec) / 1000000.0;

    // -------- OUTPUT --------
    printf("\n===== PERFORMANCE COMPARISON =====\n");
    printf("Process Execution Time : %.6f sec\n", process_time);
    printf("Thread Execution Time  : %.6f sec\n", thread_time);

    if (thread_time < process_time) {
        printf("Result: Threads are faster than processes\n");
    } else {
        printf("Result: Processes are slower due to overhead\n");
    }

    printf("=================================\n\n");
}
