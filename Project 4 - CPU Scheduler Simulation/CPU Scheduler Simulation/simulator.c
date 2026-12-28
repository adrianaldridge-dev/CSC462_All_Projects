#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"
#include "scheduler_policy.h"

void print_metrics(pcb_t processes[], int n);

// Core Simulation Driver Loop
void run_simulation(
	pcb_t processes[], 
	int n, 
	scheduler_policy_t *policy)
{    
    printf("\n========================================\n");
    printf("Running Policy: %s\n", policy->name);
    printf("========================================\n");
	
    policy->init();
	
    int current_time = 0;
    int completed = 0;
    int proc_index = 0;
    pcb_t *running_process = NULL;
	
    // Sort processes by arrival time initially to ensure clean entry sequencing
    // (A simple bubble sort for the mock array)
    for (int i = 0; i < n - 1; i++)
	{
        for (int j = 0; j < n - i - 1; j++)
		{
            if (processes[j].arrival_time > processes[j+1].arrival_time)
			{
                pcb_t temp = processes[j];
                processes[j] = processes[j+1];
                processes[j+1] = temp;
            }
        }
    }
	
    // Reset runtime states
    for (int i = 0; i < n; i++)
	{
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].wait_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].response_time = -1;
        processes[i].time_in_quantum = 0;
    }
	
    // Main Tick Loop
    while (completed < n)
	{
        // Check for newly arriving processes at the current time tick
        while (proc_index < n && 
			   processes[proc_index].arrival_time <= current_time)
		{
            printf("[Time %03d] Process %d arrived\n", 
				current_time, processes[proc_index].pid);
            policy->add(&processes[proc_index]);
            proc_index++;
        }
		
        // If CPU is free or policy demands re-evaluation, ask scheduler for next process
        // (For simple schedulers, this is called when running process finishes or yields)
		/*
        if (running_process == NULL || 
			running_process->remaining_time == 0)
		{
            if (running_process != NULL && 
				running_process->remaining_time == 0)
			{
                running_process->turnaround_time = 
					current_time - running_process->arrival_time;
                running_process->wait_time = 
					running_process->turnaround_time - 
					running_process->burst_time;
					
                printf("[Time %03d] Process %d finished\n", 
					current_time, running_process->pid);
					
                running_process = NULL;
                completed++;
            }
			
			printf("SCHEDULED\n");
            running_process = policy->schedule(current_time);
			
            if (running_process != NULL)
			{
				if (running_process->response_time == -1)
				{
					running_process->response_time = 
						current_time - running_process->arrival_time;
				}
			}
        }
		*/
		
		if (running_process != NULL)
		{
			if (running_process->remaining_time == 0)
			{
				running_process->turnaround_time = 
					current_time - running_process->arrival_time;
				running_process->wait_time = 
					running_process->turnaround_time - 
					running_process->burst_time;
					
				printf("[Time %03d] Process %d finished\n", 
					current_time, running_process->pid);
					
				running_process = NULL;
				completed++;
			}
		}
		
		if (completed < n)
        {
			running_process = policy->schedule(current_time);
			
            if (running_process != NULL)
			{
				if (running_process->response_time == -1)
				{
					running_process->response_time = 
						current_time - running_process->arrival_time;
				}
			}
        }
		
        // Execute running process for 1 time tick
        if (running_process != NULL)
		{
            if (running_process->remaining_time == 
				processes[running_process->pid - 1].burst_time)
			{
                // Just started or resumed execution this tick
            }
			
            running_process->remaining_time--;
            running_process->time_in_quantum++;

			if (running_process->remaining_time < 0)
			{
				printf("[Time %03d] Scheduled expired Process %d for execution\n", current_time, running_process->pid);
			} else {
				printf("[Time %03d] Process %d executing (Remaining: %d)\n", 
					current_time, running_process->pid, 
					running_process->remaining_time);
			}
        } else {
            printf("[Time %03d] CPU Idle\n", current_time);
        }
		
        // Advance global clock
        current_time++;
		
        // Safety break for infinite loops during student debugging
        if (current_time > 50)
		{
            printf("Simulation safety break: exceeded 50 ticks.\n");
            break;
        }
    }
	
    print_metrics(processes, n);
}

// Helper to print final metrics summary
void print_metrics(pcb_t processes[], int n)
{
    float total_wait = 0, total_ta = 0;
	
    printf("\n--- Performance Metrics ---\n");
    printf("PID\tArrival\tBurst\tWaiting\tTurnaround\tResponse\n");
	
    for (int i = 0; i < n; i++)
	{
        printf("%d\t%d\t%d\t%d\t%d\t\t%d\n",
            processes[i].pid,
            processes[i].arrival_time,
            processes[i].burst_time,
            processes[i].wait_time,
            processes[i].turnaround_time,
            processes[i].response_time
        );
		
        total_wait += processes[i].wait_time;
        total_ta += processes[i].turnaround_time;
    }
	
    printf("\nAverage Waiting Time: %.2f\n", total_wait / n);
    printf("Average Turnaround Time: %.2f\n", total_ta / n);
}

int main(int argc, char *argv[])
{
    FILE *file;
    char policy_str[32];
    int rr_quantum = 2;
	int mlfq_quanta[2] = {2, 4};
    int num_processes = 0;
	
    if (argc < 2)
	{
        printf("Usage: %s <test_file.in>\n", argv[0]);
        return 1;
    }
	
    file = fopen(argv[1], "r");
	
    if (!file)
	{
        perror("Error opening test file");
        return 1;
    }
	
    // Parse header fields from .in file
    fscanf(file, "POLICY: %s\n", policy_str);
	
	printf("POLICY: '%s'\n", policy_str);
    
	// Parse quantum time
	if (strcmp(policy_str, "ROUND_ROBIN") == 0) 
	{
		fscanf(file, "QUANTUM: %d\n", &rr_quantum);
		// Pass to RR policy via a setter
		rr_set_quantum(rr_quantum);
	}
	else if (strcmp(policy_str, "MLFQ") == 0)
	{
		fscanf(file, "QUANTA: %d, %d\n", &mlfq_quanta[0], &mlfq_quanta[1]);
		// Pass quanta to MLFQ policy
		mlfq_set_quanta(mlfq_quanta[0], mlfq_quanta[1]);
	}
	
    fscanf(file, "PROCESSES: %d\n", &num_processes);
	
    pcb_t *workload = (pcb_t*)malloc(sizeof(pcb_t) * num_processes);
	
    for (int i = 0; i < num_processes; i++)
	{
        workload[i].pid = i + 1;
		
        fscanf(file, "%d, %d, %d\n", 
			&workload[i].pid, 
			&workload[i].arrival_time, 
			&workload[i].burst_time);
			
        workload[i].remaining_time = workload[i].burst_time;
        workload[i].priority = 0;
        workload[i].wait_time = 0;
        workload[i].turnaround_time = 0;
        workload[i].response_time = -1;
        workload[i].time_in_quantum = 0;
    }
	
    fclose(file);
	
    // Map policy string to struct binding and run
    scheduler_policy_t *policy = &fcfs_policy;
	
    if (strcmp(policy_str, "ROUND_ROBIN") == 0)
        policy = &rr_policy;
    else if (strcmp(policy_str, "MLFQ") == 0) 
        policy = &mlfq_policy;
	
    run_simulation(workload, num_processes, policy);
	
    free(workload);
	
    return 0;
}
