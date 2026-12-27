#define _XOPEN_SOURCE 700

#include "fiber_internal.h"
#include <stdlib.h>

ucontext_t scheduler_context;

fiber_t *current_fiber = NULL;

fiber_queue_t ready_queue;
fiber_queue_t blocked_queue;
fiber_queue_t finished_queue;

unsigned long next_fiber_id = 1;
int scheduler_initialized = 0;

size_t blocked_count = 0;

static int scheduler_running = 0;

int fiber_init(void)
{
    if (scheduler_initialized)
        return 0;

    queue_init(&ready_queue);
    queue_init(&blocked_queue);
    queue_init(&finished_queue);

    current_fiber = NULL;
    next_fiber_id = 1;
    blocked_count = 0;

    scheduler_initialized = 1;
    return 0;
}

static void cleanup_finished_fibers(void)
{
    fiber_t *fiber;

    while ((fiber = queue_pop(&finished_queue)) != NULL)
    {
        free(fiber->stack);
        free(fiber);
    }
}

int fiber_run(void)
{
    if (!scheduler_initialized || scheduler_running)
        return -1;

    scheduler_running = 1;

    while (ready_queue.head != NULL)
    {
        current_fiber = queue_pop(&ready_queue);
        current_fiber->state = FIBER_RUNNING;

        if (swapcontext(&scheduler_context,
                        &current_fiber->context) == -1)
        {
            current_fiber->state = FIBER_READY;
            queue_push(&ready_queue, current_fiber);

            current_fiber = NULL;
            scheduler_running = 0;
            return -1;
        }

        current_fiber = NULL;
        cleanup_finished_fibers();
    }

    scheduler_running = 0;

    if (blocked_count > 0)
        return -1;

    return 0;
}
