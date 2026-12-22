#define _XOPEN_SOURCE 700

#include "fiber_internal.h"
#include <stdlib.h>

/* Scheduler context */
ucontext_t scheduler_context;

/* Currently executing fiber */
fiber_t *current_fiber = NULL;

/* Fiber queues */
fiber_queue_t ready_queue;
fiber_queue_t blocked_queue;
fiber_queue_t finished_queue;

/* Internal scheduler state */
unsigned long next_fiber_id = 1;
int scheduler_initialized = 0;

static int scheduler_running = 0;

/* Initialize FiberCore */
int fiber_init(void)
{
    if (scheduler_initialized)
    {
        return 0;
    }

    queue_init(&ready_queue);
    queue_init(&blocked_queue);
    queue_init(&finished_queue);

    current_fiber = NULL;
    next_fiber_id = 1;

    scheduler_initialized = 1;

    return 0;
}

/* Release memory belonging to finished fibers */
static void cleanup_finished_fibers(void)
{
    fiber_t *fiber;

    while ((fiber = queue_pop(&finished_queue)) != NULL)
    {
        free(fiber->stack);
        free(fiber);
    }
}

/* Execute all ready fibers */
int fiber_run(void)
{
    if (!scheduler_initialized || scheduler_running)
    {
        return -1;
    }

    scheduler_running = 1;

    while (ready_queue.head != NULL)
    {
        /* Select the next ready fiber */
        current_fiber = queue_pop(&ready_queue);

        /* Mark it as running */
        current_fiber->state = FIBER_RUNNING;

        /* Switch from scheduler to fiber */
        if (swapcontext(&scheduler_context,
                        &current_fiber->context) == -1)
        {
            /* Restore the fiber to the ready queue */
            current_fiber->state = FIBER_READY;
            queue_push(&ready_queue, current_fiber);

            current_fiber = NULL;
            scheduler_running = 0;

            return -1;
        }

        /* Fiber yielded or finished */
        current_fiber = NULL;

        /* Reclaim completed fibers */
        cleanup_finished_fibers();
    }

    scheduler_running = 0;

    return 0;
}
