#ifndef SCHEDULER_POLICY_H
#define SCHEDULER_POLICY_H

// Student-implemented policy hooks
void fcfs_init(void);
void fcfs_add(pcb_t *p);
pcb_t* fcfs_schedule(int current_time);

void rr_set_quantum(int quantum);
void rr_init(void);
void rr_add(pcb_t *p);
pcb_t* rr_schedule(int current_time);

void mlfq_set_quanta(int quanta1, int quanta2);
void mlfq_init(void);
void mlfq_add(pcb_t *p);
pcb_t* mlfq_schedule(int current_time);

// Policy Struct Bindings
scheduler_policy_t fcfs_policy = {
    .name = "FCFS",
    .init = fcfs_init,
    .add = fcfs_add,
    .schedule = fcfs_schedule
};

scheduler_policy_t rr_policy = {
    .name = "Round Robin",
    .init = rr_init,
    .add = rr_add,
    .schedule = rr_schedule
};

scheduler_policy_t mlfq_policy = {
    .name = "MLFQ",
    .init = mlfq_init,
    .add = mlfq_add,
    .schedule = mlfq_schedule
};

#endif
