# Round-Robin Process Scheduler

A Unix-based time-sharing scheduler implemented in C that simulates Round-Robin CPU scheduling using POSIX signals and process control.

---

## Overview

This program forks multiple child processes and schedules them in a round-robin fashion using a real-time interval timer (`SIGALRM`). Each process is given a fixed time slice to execute before being preempted and replaced by the next in the queue. Processes run until their burst time is exhausted, at which point they are terminated and removed from the rotation.

---

## How It Works

1. The user inputs a name and burst time (in seconds) for each process.
2. The parent process forks `N` children, each of which simulates work by printing to stdout in a loop.
3. All children are initially stopped via `SIGSTOP`.
4. A repeating interval timer fires every `TIME_SLICE` seconds, triggering the `SIGALRM` handler.
5. On each timer interrupt, the scheduler:
   - Stops the currently running process (`SIGSTOP`)
   - Decrements its remaining burst time
   - Kills it (`SIGKILL`) if its burst time is depleted
   - Advances to the next non-finished process
   - Resumes it (`SIGCONT`)
6. Once all processes finish, the scheduler exits.

---

## Configuration

| Constant | Default | Description |
| :--- | :--- | :--- |
| `NUM_PROCESSES` | `3` | Number of processes to schedule |
| `TIME_SLICE` | `2` | Duration of each time slice in seconds |
| `NAME_LEN` | `20` | Maximum length of a process name |

These can be adjusted by modifying the `#define` values at the top of `rr.c`.

---

## Requirements

- A Unix-like operating system (Linux, macOS)
- GCC or any C99-compatible compiler.

---

## Build & Run

```bash
# Compile
gcc -o rr rr.c

# Run
./rr
```

### Example Session

```
Enter name for process 1: Alpha
Enter burst time for Alpha (seconds): 6
Enter name for process 2: Beta
Enter burst time for Beta (seconds): 4
Enter name for process 3: Gamma
Enter burst time for Gamma (seconds): 2

Starting Time-Sharing Scheduler
Time Slice = 2 seconds

-> Starting Alpha (PID 12301)
Process Alpha (PID 12301) executing...
Process Alpha (PID 12301) executing...

Switching to Beta (PID 12302)
Process Beta (PID 12302) executing...
...
Process Gamma FINISHED

All processes finished. Scheduler exiting.
```

---

## Signals Used

| Signal | Purpose |
| :--- | :--- |
| `SIGSTOP` | Pause a running child process |
| `SIGCONT` | Resume a stopped child process |
| `SIGKILL` | Terminate a process whose burst time is exhausted |
| `SIGALRM` | Timer interrupt that drives the scheduler |

---

## Limitations

- Burst time is decremented by `TIME_SLICE` on each context switch, not by actual CPU time measured — this is a simulation.
- The scheduler does not account for I/O wait or priority levels.
- `SIGALRM`-based scheduling is not suitable for production use; this is intended as an educational demonstration of OS scheduling concepts.

---

## License

MIT
