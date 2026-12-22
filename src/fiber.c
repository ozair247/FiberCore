#define _XOPEN_SOURCE 700

#include "fiber_internal.h"
#include <stdlib.h>

/* Entry point executed when a fiber starts */
static void fiber_trampoline(void)
{
    if (current_fiber == NULL)
    {
        abort();
    }

    current_fiber->function(current_fiber->arg);

    fiber_exit();
}

/* Create a new fiber */
int fiber_create(fiber_t **fiber,
                 fiber_func_t function,
                 void *arg)
{
    if (fiber == NULL || function == NULL)
    {
        return -1;
    }

    if (!scheduler_initialized)
    {
        return -1;
    }

    fiber_t *new_fiber = malloc(sizeof(fiber_t));

    if (new_fiber == NULL)
    {
        return -1;
    }

    new_fiber->stack = malloc(FIBER_STACK_SIZE);

    if (new_fiber->stack == NULL)
    {
        free(new_fiber);
        return -1;
    }

    new_fiber->id = next_fiber_id++;
    new_fiber->stack_size = FIBER_STACK_SIZE;
    new_fiber->state = FIBER_READY;
    new_fiber->function = function;
    new_fiber->arg = arg;
    new_fiber->next = NULL;

    if (getcontext(&new_fiber->context) == -1)
    {
        free(new_fiber->stack);
        free(new_fiber);
        return -1;
    }

    new_fiber->context.uc_stack.ss_sp = new_fiber->stack;
    new_fiber->context.uc_stack.ss_size = new_fiber->stack_size;
    new_fiber->context.uc_stack.ss_flags = 0;

    new_fiber->context.uc_link = &scheduler_context;

    makecontext(&new_fiber->context, fiber_trampoline, 0);

    queue_push(&ready_queue, new_fiber);

    *fiber = new_fiber;

    return 0;
}

/* Terminate the currently executing fiber */
void fiber_exit(void)
{
    if (current_fiber == NULL)
    {
        abort();
    }

    current_fiber->state = FIBER_FINISHED;

    queue_push(&finished_queue, current_fiber);

    if (swapcontext(&current_fiber->context, &scheduler_context) == -1)
    {
        abort();
    }

    abort();
}
/* Voluntarily yield CPU control */
void fiber_yield(void)
{
    if (current_fiber == NULL)
    {
        return;
    }

    /* Mark the current fiber as ready */
    current_fiber->state = FIBER_READY;

    /* Add it to the end of the ready queue */
    queue_push(&ready_queue, current_fiber);

    /* Switch execution back to the scheduler */
    if (swapcontext(&current_fiber->context, &scheduler_context) == -1)
    {
        abort();
    }
}
/* Return the currently executing fiber */
fiber_t *fiber_self(void)
{
    return current_fiber;
}
