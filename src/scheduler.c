#define _DEFAULT_SOURCE
#define _XOPEN_SOURCE 700

#include "fiber_internal.h"

#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

ucontext_t scheduler_context;

fiber_t *current_fiber = NULL;

fiber_queue_t ready_queue;
fiber_queue_t blocked_queue;
fiber_queue_t finished_queue;

unsigned long next_fiber_id = 1;
int scheduler_initialized = 0;

size_t blocked_count = 0;

static int scheduler_running = 0;

/* Block SIGALRM and preserve the previous signal mask. */
int fiber_signal_block(sigset_t *old_mask)
{
    sigset_t alarm_set;

    sigemptyset(&alarm_set);
    sigaddset(&alarm_set, SIGALRM);

    return sigprocmask(SIG_BLOCK, &alarm_set, old_mask);
}

/* Restore the signal mask saved by fiber_signal_block(). */
int fiber_signal_restore(const sigset_t *old_mask)
{
    return sigprocmask(SIG_SETMASK, old_mask, NULL);
}

/*
 * Timer handler.
 *
 * This implementation uses swapcontext() from a signal handler.
 * POSIX does not guarantee that operation to be async-signal-safe.
 * This is an educational Linux-specific implementation.
 */
static void timer_handler(int signal_number)
{
    (void)signal_number;

    int saved_errno = errno;

    if (current_fiber != NULL && scheduler_running)
    {
        current_fiber->state = FIBER_READY;
        queue_push(&ready_queue, current_fiber);

        if (swapcontext(&current_fiber->context,
                        &scheduler_context) == -1)
        {
            _exit(127);
        }
    }

    errno = saved_errno;
}

int fiber_init(void)
{
    sigset_t old_mask;

    if (scheduler_initialized)
        return 0;

    if (fiber_signal_block(&old_mask) == -1)
        return -1;

    queue_init(&ready_queue);
    queue_init(&blocked_queue);
    queue_init(&finished_queue);

    current_fiber = NULL;
    next_fiber_id = 1;
    blocked_count = 0;

    scheduler_initialized = 1;

    fiber_signal_restore(&old_mask);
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

/* Increase the waiting time of every ready fiber. */
static void update_priority_aging(void)
{
    fiber_t *fiber = ready_queue.head;

    while (fiber != NULL)
    {
        fiber->waiting_time++;

        if (fiber->waiting_time % 3 == 0 &&
            fiber->effective_priority < FIBER_PRIORITY_HIGH)
        {
            fiber->effective_priority++;
        }

        fiber = fiber->next;
    }
}

/* Select the highest effective-priority fiber, preserving FIFO ties. */
static fiber_t *queue_pop_highest_priority(void)
{
    fiber_t *fiber = ready_queue.head;

    if (fiber == NULL)
        return NULL;

    fiber_t *best = fiber;
    fiber_t *best_previous = NULL;
    fiber_t *previous = NULL;

    while (fiber != NULL)
    {
        if (fiber->effective_priority > best->effective_priority)
        {
            best = fiber;
            best_previous = previous;
        }

        previous = fiber;
        fiber = fiber->next;
    }

    if (best_previous == NULL)
        ready_queue.head = best->next;
    else
        best_previous->next = best->next;

    if (ready_queue.tail == best)
        ready_queue.tail = best_previous;

    best->next = NULL;
    ready_queue.count--;

    best->waiting_time = 0;
    best->effective_priority = best->priority;

    return best;
}

int fiber_run(void)
{
    sigset_t original_mask;

    struct sigaction new_action;
    struct sigaction old_action;

    struct itimerval new_timer;
    struct itimerval old_timer;
    struct itimerval disabled_timer;

    int result = 0;
    int action_installed = 0;
    int timer_installed = 0;

    if (!scheduler_initialized || scheduler_running)
        return -1;

    /* Keep the scheduler protected from timer interruptions. */
    if (fiber_signal_block(&original_mask) == -1)
        return -1;

    if (getitimer(ITIMER_REAL, &old_timer) == -1)
    {
        fiber_signal_restore(&original_mask);
        return -1;
    }

    memset(&new_action, 0, sizeof(new_action));
    new_action.sa_handler = timer_handler;
    sigemptyset(&new_action.sa_mask);
    sigaddset(&new_action.sa_mask, SIGALRM);
    new_action.sa_flags = 0;

    if (sigaction(SIGALRM, &new_action, &old_action) == -1)
    {
        fiber_signal_restore(&original_mask);
        return -1;
    }

    action_installed = 1;

    memset(&new_timer, 0, sizeof(new_timer));

    new_timer.it_value.tv_sec = 0;
    new_timer.it_value.tv_usec = FIBER_TIMER_INTERVAL_US;
    new_timer.it_interval.tv_sec = 0;
    new_timer.it_interval.tv_usec = FIBER_TIMER_INTERVAL_US;

    if (setitimer(ITIMER_REAL, &new_timer, NULL) == -1)
        goto cleanup;

    timer_installed = 1;
    scheduler_running = 1;

    while (ready_queue.head != NULL)
    {
        update_priority_aging();

        current_fiber = queue_pop_highest_priority();

        if (current_fiber == NULL)
            break;

        current_fiber->state = FIBER_RUNNING;

        if (swapcontext(&scheduler_context,
                        &current_fiber->context) == -1)
        {
            current_fiber->state = FIBER_READY;
            queue_push(&ready_queue, current_fiber);

            current_fiber = NULL;
            result = -1;
            break;
        }

        current_fiber = NULL;
        cleanup_finished_fibers();
    }

    if (blocked_count > 0 && result == 0)
        result = -1;

cleanup:
    scheduler_running = 0;
    current_fiber = NULL;

    if (timer_installed)
    {
        memset(&disabled_timer, 0, sizeof(disabled_timer));

        if (setitimer(ITIMER_REAL, &disabled_timer, NULL) == -1)
            result = -1;

        /* Reinstate the timer configuration saved before fiber_run(). */
        if (setitimer(ITIMER_REAL, &old_timer, NULL) == -1)
            result = -1;
    }

    if (action_installed)
        sigaction(SIGALRM, &old_action, NULL);

    fiber_signal_restore(&original_mask);

    return result;
}
