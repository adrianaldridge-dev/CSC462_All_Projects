# CPU Scheduler Simulation Project Specification

**Course:** CSC 462 Principles of Operating Systems

## 1. Overview

In this project, you will build and understand the inner workings of process scheduling by implementing three classic scheduling policies within a modular C simulation framework:

1. **First Come, First Serve (FCFS)**
    
2. **Round Robin (RR)**
    
3. **Multi-Level Feedback Queue (MLFQ)**
    

Rather than dealing with low-level kernel implementation, you will work inside a pre-written, discrete-event simulation framework. Your sole focus will be implementing the scheduling algorithms that manage process state transitions, queue selection, and quantum tracking.

### Learning Objectives
- Understand process control blocks (PCBs) and single-queue scheduling.
- Maintain internal static state (`current_fcfs_process`) to persist execution decisions across clock ticks without altering function signatures.
- Handle non-preemptive CPU allocation correctly.

## 2. Provided Framework Architecture

The project repository is split into modular components so you can focus strictly on the scheduling logic:

- **`scheduler.h`**: Defines core data structures including the Process Control Block (`pcb_t`), abstract queue nodes (`queue_t`), and the unified policy interface (`scheduler_policy_t`).
    
- **`scheduler_policy.h`**: Declares the function hooks and struct bindings for FCFS, Round Robin, and MLFQ.
    
- **`queue.c`**: Provides ready-to-use queue primitives (`init_queue`, `enqueue`, `dequeue`, `is_queue_empty`).
    
- **`simulator.c`**: Manages the global clock tick loop, process arrival parsing, CPU execution state, and automatic performance metric calculations.
    
- **`scheduler.c`**: **(Your Target)** The stub file where you will implement your scheduling routines.

**You should only modify scheduler.c. No other file should be modified.** 

## 3. Implementation Requirements

The initialization and process insertion has already been implemented for you. Your task is to implement the next-process selection (schedule) logic for the scheduling policies inside `scheduler.c`:

### Part 1 (Required): FCFS Scheduling

- **Behavior:** Non-preemptive scheduling policy that services processes in the exact order they arrive in the ready queue.
    
- **Functions to complete:** `fcfs_schedule`.

### Part 2 (Required): Round Robin (RR) Scheduling

- **Behavior:** Preemptive scheduling policy utilizing a fixed time quantum. If a process exceeds its allocated time slice (`rr_quantum`) without completing, it is preempted and moved back to the tail of the ready queue.
    
- **Functions to complete:** `rr_schedule`.

### Part 3 (Optional): Multi-Level Feedback Queue (MLFQ)

- **Behavior:** A dynamic multi-tier scheduling architecture composed of lower-level primitives.
    
    - **Tier Structure:** Implement a 3-tier queue setup (e.g., Queue 0 and Queue 1 use Round Robin with increasing quanta; Queue 2 uses FCFS for background tasks).
        
    - **Demotion Rules:** New processes enter the highest priority queue (Queue 0). If a process exhausts its allotted time quantum on a tiered queue without completing or blocking, it is demoted to a lower-priority queue.
        
- **Functions to complete:** `mlfq_schedule`.

.
## 4: Hints & FAQ

### General Architecture Rules
- **Do not modify driver or header signatures:** The simulator driver calls `policy->schedule(current_time)` on every clock tick. Your scheduler must remember who is running using `static` pointers.
- **Clock Ticks vs. Quanta:** Remember that a process running on the CPU accumulates ticks. Make sure you increment `time_in_quantum` appropriately in your tracking or handle time slice thresholds correctly.

.
### First-Come, First-Served (FCFS)
- **Hint:** FCFS is non-preemptive. Once a process gets the CPU, it runs until `remaining_time == 0`.
- **Question to ask yourself:** If `current_fcfs_process` is still active and has work to do, should you look at the queue? What should happen when it finishes?

### Round Robin (RR)
- **Hint:** Watch your event order! When a process exhausts its quantum, it must be reset (`time_in_quantum = 0`), sent to the back of the queue via `enqueue()`, and cleared from `current_rr_process` so a new process can be scheduled.
- **Common Pitfall:** Dequeuing a process on *every* single tick regardless of whether its quantum expired will break the rotation order. Check if the current process is allowed to keep running first.

### Multi-Level Feedback Queue (MLFQ)
- **Hint:** Think of MLFQ as a hierarchy of rules evaluated in a specific order:
  1. Did the current process finish? If so, clear it.
  2. Did the current process run out of its tier's quantum (on Q0 or Q1)? If so, demote its priority level, increment its tier, re-enqueue it, and clear the active process.
  3. Is there a process in a *higher* priority queue that needs to preempt the current lower-tier process?
  4. If the CPU is free, grab the highest-priority non-empty queue.
- **Debugging Tip:** Print or trace queue states if processes get stuck in CPU Idle while work remains.

## 5. Compilation and Testing

A `Makefile` is provided to compile the simulation engine and your scheduler implementations.

To build the executable, run:

```
make
```

To run the simulation suite and verify your trace outputs and performance metrics (average waiting time and turnaround time), execute:

```
./simulator <path to test file>
```

To run all of the tests:

```
sh ./runtests.sh
```

## 6. Deliverables

- Complete and properly commented implementation of `scheduler.c` for Canvas submission.