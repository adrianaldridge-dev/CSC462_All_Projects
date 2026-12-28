#include <stdio.h>
#include <stddef.h>
#include "scheduler.h"

// --- Part 1 (Required) ---
// FCFS Implementation
static queue_t fcfs_q;
static pcb_t *current_fcfs_process = NULL; // Track current process

void fcfs_init(void) 
{
	init_queue(&fcfs_q);
	current_fcfs_process = NULL;
}

void fcfs_add(pcb_t *p) 
{
	enqueue(&fcfs_q, p);
}

pcb_t* fcfs_schedule(int current_time) 
{
	// Continue running the current process until it finishes
    if (current_fcfs_process != NULL)
    {
        if (current_fcfs_process->remaining_time > 0)
        {
            return current_fcfs_process;
        }

        current_fcfs_process = NULL;
    }

    // Select the next process in arrival order
    current_fcfs_process = dequeue(&fcfs_q);

    return current_fcfs_process;
}


// --- Part 2 (Required) ---
// Round Robin Implementation
static queue_t rr_q;
static int rr_quantum;
static pcb_t *current_rr_process = NULL;

void rr_set_quantum(int quantum)
{
	rr_quantum = quantum;
}

void rr_init(void)
{
	init_queue(&rr_q);
	current_rr_process = NULL;
}

void rr_add(pcb_t *p)
{
	p->time_in_quantum = 0;
	enqueue(&rr_q, p);
}

pcb_t* rr_schedule(int current_time)
{
	// Check whether the current process has finished
    if (current_rr_process != NULL)
    {
        if (current_rr_process->remaining_time <= 0)
        {
            current_rr_process = NULL;
        }
        // Check whether the process has used its quantum
        else if (current_rr_process->time_in_quantum >= rr_quantum)
        {
            current_rr_process->time_in_quantum = 0;
            enqueue(&rr_q, current_rr_process);
            current_rr_process = NULL;
        }
    }

    // Select the next process if none is currently running
    if (current_rr_process == NULL)
    {
        current_rr_process = dequeue(&rr_q);
    }

    return current_rr_process;
}


// --- Part 3 (Optional) ---
// Multi-Level Feedback Queue Policy
// For simplicity lets define the following:
// 3 Tiers:
// Q0: High Priority RR
// Q1: Medium Priority RR
// Q2: Low Priority FCFS
static queue_t mlfq_queues[3];
// Quanta for Q0 and Q1
static int mlfq_quanta[2] = {2, 4};
static pcb_t *current_mlfq_process = NULL;
static int current_mlfq_tier = -1;

void mlfq_set_quanta(int quanta1, int quanta2)
{
	mlfq_quanta[0] = quanta1;
	mlfq_quanta[1] = quanta2;
}

void mlfq_init(void)
{
	for (int i = 0; i < 3; i++) {
		init_queue(&mlfq_queues[i]);
	}

	current_mlfq_process = NULL;
	current_mlfq_tier = -1;
}

void mlfq_add(pcb_t *p)
{
	// New processes enter highest priority queue
	p->priority = 0;
	p->time_in_quantum = 0;
	enqueue(&mlfq_queues[0], p);
}

pcb_t* mlfq_schedule(int current_time)
{	
    // Check whether the current process has finished
    if (current_mlfq_process != NULL)
    {
        if (current_mlfq_process->remaining_time <= 0)
        {
            current_mlfq_process = NULL;
            current_mlfq_tier = -1;
        }
        // Demote the process when its quantum expires
        else if (current_mlfq_tier < 2 &&
                 current_mlfq_process->time_in_quantum >=
                 mlfq_quanta[current_mlfq_tier])
        {
            current_mlfq_tier++;
            current_mlfq_process->priority = current_mlfq_tier;
            current_mlfq_process->time_in_quantum = 0;

            enqueue(&mlfq_queues[current_mlfq_tier],
                    current_mlfq_process);

            current_mlfq_process = NULL;
            current_mlfq_tier = -1;
        }
    }

    // Preempt the current process if a higher-priority queue has work
    if (current_mlfq_process != NULL)
    {
        for (int i = 0; i < current_mlfq_tier; i++)
        {
            if (!is_queue_empty(&mlfq_queues[i]))
            {
                enqueue(&mlfq_queues[current_mlfq_tier],
                        current_mlfq_process);

                current_mlfq_process = NULL;
                current_mlfq_tier = -1;
                break;
            }
        }
    }

    // Select the highest-priority available process
    if (current_mlfq_process == NULL)
    {
        for (int i = 0; i < 3; i++)
        {
            if (!is_queue_empty(&mlfq_queues[i]))
            {
                current_mlfq_process = dequeue(&mlfq_queues[i]);
                current_mlfq_tier = i;
                break;
            }
        }
    }

    return current_mlfq_process;
}
