#define _XOPEN_SOURCE 700

#include "fiber_internal.h"

#include <stdlib.h>

static void fiber_trampoline(void)
{
    if (current_fiber == NULL)
        abort();

    current_fiber->function(current_fiber->arg);
    fiber_exit();
}

int fiber_create(fiber_t **fiber, fiber_func_t function, void *arg)
{
    sigset_t old_mask;

    if (fiber == NULL || function == NULL)
        return -1;

    if (!scheduler_initialized)
        return -1;

    if (fiber_signal_block(&old_mask) == -1)
        return -1;

    fiber_t *new_fiber = malloc(sizeof(fiber_t));

    if (new_fiber == NULL)
    {
        fiber_signal_restore(&old_mask);
        return -1;
    }

    new_fiber->stack = malloc(FIBER_STACK_SIZE);

    if (new_fiber->stack == NULL)
    {
        free(new_fiber);
        fiber_signal_restore(&old_mask);
        return -1;
    }

    new_fiber->id = next_fiber_id++;
    new_fiber->stack_size = FIBER_STACK_SIZE;
    new_fiber->state = FIBER_READY;
    new_fiber->priority = FIBER_PRIORITY_NORMAL;
    new_fiber->effective_priority = FIBER_PRIORITY_NORMAL;
    new_fiber->waiting_time = 0;

    new_fiber->function = function;
    new_fiber->arg = arg;

    new_fiber->next = NULL;
    new_fiber->wait_next = NULL;

    if (getcontext(&new_fiber->context) == -1)
    {
        free(new_fiber->stack);
        free(new_fiber);
        fiber_signal_restore(&old_mask);
        return -1;
    }

    new_fiber->context.uc_stack.ss_sp = new_fiber->stack;
    new_fiber->context.uc_stack.ss_size = new_fiber->stack_size;
    new_fiber->context.uc_stack.ss_flags = 0;
    new_fiber->context.uc_link = &scheduler_context;

    /* Allow timer interrupts when this fiber starts executing. */
    sigdelset(&new_fiber->context.uc_sigmask, SIGALRM);

    makecontext(&new_fiber->context, fiber_trampoline, 0);

    queue_push(&ready_queue, new_fiber);
    *fiber = new_fiber;

    fiber_signal_restore(&old_mask);
    return 0;
}

void fiber_exit(void)
{
    sigset_t old_mask;

    if (current_fiber == NULL)
        abort();

    if (fiber_signal_block(&old_mask) == -1)
        abort();

    current_fiber->state = FIBER_FINISHED;
    queue_push(&finished_queue, current_fiber);

    if (swapcontext(&current_fiber->context,
                    &scheduler_context) == -1)
        abort();

    abort();
}

void fiber_yield(void)
{
    sigset_t old_mask;

    if (current_fiber == NULL)
        return;

    if (fiber_signal_block(&old_mask) == -1)
        abort();

    current_fiber->state = FIBER_READY;
    queue_push(&ready_queue, current_fiber);

    if (swapcontext(&current_fiber->context,
                    &scheduler_context) == -1)
        abort();

    /* Restore the mask only after this fiber resumes. */
    if (fiber_signal_restore(&old_mask) == -1)
        abort();
}

fiber_t *fiber_self(void)
{
    return current_fiber;
}

int fiber_set_priority(fiber_t *fiber, fiber_priority_t priority)
{
    sigset_t old_mask;

    if (fiber == NULL)
        return -1;

    if (priority < FIBER_PRIORITY_LOW ||
        priority > FIBER_PRIORITY_HIGH)
        return -1;

    if (fiber_signal_block(&old_mask) == -1)
        return -1;

    if (fiber->state == FIBER_FINISHED)
    {
        fiber_signal_restore(&old_mask);
        return -1;
    }

    fiber->priority = priority;
    fiber->effective_priority = priority;
    fiber->waiting_time = 0;

    fiber_signal_restore(&old_mask);
    return 0;
}

int fiber_get_priority(fiber_t *fiber, fiber_priority_t *priority)
{
    sigset_t old_mask;

    if (fiber == NULL || priority == NULL)
        return -1;

    if (fiber_signal_block(&old_mask) == -1)
        return -1;

    if (fiber->state == FIBER_FINISHED)
    {
        fiber_signal_restore(&old_mask);
        return -1;
    }

    *priority = fiber->priority;

    fiber_signal_restore(&old_mask);
    return 0;
}
