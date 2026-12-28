# CSC462_All_Projects

Course projects for CSC 462: Principles of Operating Systems.

## Project 1: Kernel Modules

Linux kernel modules that demonstrate communication through the `/proc` virtual filesystem.

- **PID module** (`Chapter3/pid_modified.c`) — Adds `/proc/pid`; writing a PID stores it in the module, and reading the entry reports the process command, PID, and state.
- **Jiffies module** (`Jiffies/jiffies.c`) — Adds `/proc/jiffies`, which reports the kernel's current `jiffies` value when read.
- **Seconds module** (`Seconds/seconds.c`) — Adds `/proc/seconds`, which reports the number of seconds elapsed since the module was loaded.

Each subdirectory includes a Makefile for building its loadable kernel module.

## Project 2: Writing Your Own Shell

The shell project (`python_aaldridge.py`) implements a basic Unix-style command shell in Python. It supports a configurable prompt, `exit` and end-of-file handling, argument parsing, `execvp` command execution, and background processes using `&`.

Run it from the project directory:

```bash
python python_aaldridge.py
```

## Project 3: Threading

The dice roller (`dice_roller.py`) uses Python's `threading` module to run three worker threads concurrently. Each thread performs 10,000 random rolls, while a lock protects the shared counters and total roll count. The program prints counts for each die value and verifies the combined roll count.

Run it with:

```bash
python dice_roller.py
```

## Project 4: CPU Scheduler Simulation

This project contains a C discrete-event simulation of CPU scheduling policies. The framework reads process workloads, maintains process control blocks and ready queues, and calculates waiting, turnaround, and response-time metrics.

The implementation supports:

- **First Come, First Served (FCFS)** — Runs processes non-preemptively in arrival order.
- **Round Robin (RR)** — Uses a configurable time quantum and cycles processes back into the ready queue.
- **Multi-Level Feedback Queue (MLFQ)** — Uses three priority tiers with round-robin quanta in the upper tiers and FCFS behavior in the lowest tier.

The main implementation and testable simulator are in `CPU Scheduler Simulation/`. Public test inputs and expected outputs are under `tests/public/`.

Build and run a workload:

```bash
cd "CPU Scheduler Simulation"
make
./simulator tests/public/test_fcfs.in
```

Run the packaged test suite with:

```bash
cd "CPU Scheduler Simulation"
sh run_tests.sh
```

