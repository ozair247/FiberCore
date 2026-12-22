#include "fiber_internal.h"

/* Initialize an empty queue */
void queue_init(fiber_queue_t *queue)
{
    queue->head = NULL;
    queue->tail = NULL;
    queue->count = 0;
}

/* Add a fiber to the end of the queue */
void queue_push(fiber_queue_t *queue, fiber_t *fiber)
{
    fiber->next = NULL;

    if (queue->head == NULL)
    {
        queue->head = fiber;
        queue->tail = fiber;
    }
    else
    {
        queue->tail->next = fiber;
        queue->tail = fiber;
    }

    queue->count++;
}

/* Remove and return the first fiber */
fiber_t *queue_pop(fiber_queue_t *queue)
{
    if (queue->head == NULL)
    {
        return NULL;
    }

    fiber_t *fiber = queue->head;

    queue->head = fiber->next;

    if (queue->head == NULL)
    {
        queue->tail = NULL;
    }

    fiber->next = NULL;
    queue->count--;

    return fiber;
}
