#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <string.h>

#define NUM_PROCESSES 3
#define NAME_LEN 20

// ===============================
// Global Scheduler Data
// ===============================
int TIME_SLICE = 2;           // seconds
pid_t pids[NUM_PROCESSES];
int burst_time[NUM_PROCESSES];
int finished[NUM_PROCESSES] = {0};

char names[NUM_PROCESSES][NAME_LEN];

int current_process = 0;
int processes_left = NUM_PROCESSES;


// ===============================
// Child Process Code
// ===============================
void child_work(int id) {
    while (1) {
        printf("Process %s (PID %d) executing...\n",
               names[id], getpid());
        sleep(1);
    }
}


// ===============================
// Scheduler (Timer Interrupt)
// ===============================
void scheduler(int signum) {
    (void)signum;

    // If all done, exit
    if (processes_left == 0) {
        printf("\nAll processes finished. Scheduler exiting.\n");
        exit(0);
    }

    // Stop current process
    kill(pids[current_process], SIGSTOP);

    // Reduce burst time
    burst_time[current_process] -= TIME_SLICE;

    if (burst_time[current_process] <= 0) {
        printf("Process %s FINISHED\n", names[current_process]);
        kill(pids[current_process], SIGKILL);
        finished[current_process] = 1;
        processes_left--;
    }

    // Move to next runnable process
    do {
        current_process = (current_process + 1) % NUM_PROCESSES;
    } while (finished[current_process]);

    printf("\nSwitching to %s (PID %d)\n",
           names[current_process], pids[current_process]);

    kill(pids[current_process], SIGCONT);
}


// ===============================
// Main (Parent = Scheduler)
// ===============================
int main() {

    // ===== USER INPUT =====
    for (int i = 0; i < NUM_PROCESSES; i++) {
        printf("Enter name for process %d: ", i + 1);
        scanf("%19s", names[i]);

        printf("Enter burst time for %s (seconds): ", names[i]);
        scanf("%d", &burst_time[i]);
    }

    printf("\nStarting Time-Sharing Scheduler\n");
    printf("Time Slice = %d seconds\n\n", TIME_SLICE);

    // ===== FORK PROCESSES =====
    for (int i = 0; i < NUM_PROCESSES; i++) {
        pids[i] = fork();

        if (pids[i] == 0) {
            child_work(i);
            exit(0);
        }
    }

    // Stop all children initially
    for (int i = 0; i < NUM_PROCESSES; i++) {
        kill(pids[i], SIGSTOP);
    }

    // Setup signal handler
    struct sigaction sa;
    sa.sa_handler = scheduler;
    sa.sa_flags = SA_RESTART;
    sigaction(SIGALRM, &sa, NULL);

    // Setup timer
    struct itimerval timer;
    timer.it_interval.tv_sec = TIME_SLICE;
    timer.it_interval.tv_usec = 0;
    timer.it_value.tv_sec = TIME_SLICE;
    timer.it_value.tv_usec = 0;
    setitimer(ITIMER_REAL, &timer, NULL);

    // Start first process
    printf("-> Starting %s (PID %d)\n",
           names[0], pids[0]);
    kill(pids[0], SIGCONT);

    // Scheduler loop
    while (1) {
        pause();
    }

    return 0;
}
