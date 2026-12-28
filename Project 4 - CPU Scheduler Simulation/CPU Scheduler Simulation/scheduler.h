#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdbool.h>

typedef enum {
    STATE_NEW,
    STATE_READY,
    STATE_RUNNING,
    STATE_TERMINATED
} process_state_t;

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;         // Used for queue tier or priority level
    int wait_time;
    int turnaround_time;
    int response_time;
    int start_time;
    int time_in_quantum;  // Tracks quantum usage for RR
} pcb_t;

// Simple Node for Queue
typedef struct node {
    pcb_t *process;
    struct node *next;
} node_t;

typedef struct {
    node_t *head;
    node_t *tail;
    int size;
} queue_t;

// The unified policy interface struct
typedef struct {
    const char *name;
    void (*init)(void);
    void (*add)(pcb_t *p);
    pcb_t* (*schedule)(int current_time);
} scheduler_policy_t;

// Queue utility declarations
void init_queue(queue_t *q);
void enqueue(queue_t *q, pcb_t *p);
pcb_t* dequeue(queue_t *q);
bool is_queue_empty(queue_t *q);

// Policy declarations exposed to the simulator
extern scheduler_policy_t fcfs_policy;
extern scheduler_policy_t rr_policy;
extern scheduler_policy_t mlfq_policy;

#endif
