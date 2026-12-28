#include <stdio.h>
#include <stdlib.h>
#include "scheduler.h"

// Queue Utility Implementations
void init_queue(queue_t *q) 
{
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
}

void enqueue(queue_t *q, pcb_t *p) 
{
    node_t *newNode = (node_t*)malloc(sizeof(node_t));
	
    newNode->process = p;
    newNode->next = NULL;
	
    if (q->tail == NULL)
	{
        q->head = q->tail = newNode;
	}
    else
	{
        q->tail->next = newNode;
        q->tail = newNode;
	}
	
    q->size++;
}

pcb_t* dequeue(queue_t *q) 
{
    if (q->head == NULL)
		return NULL;
	
    node_t *temp = q->head;
    pcb_t *p = temp->process;
    q->head = q->head->next;
	
    if (q->head == NULL)
		q->tail = NULL;
	
    free(temp);
    q->size--;
	
    return p;
}

bool is_queue_empty(queue_t *q)
{
    return q->head == NULL;
}
