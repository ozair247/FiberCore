#include "fiber.h"
#include <stdio.h>

#define WAITERS 3

static fiber_mutex_t *mutex;
static fiber_cond_t *condition;

static int ready = 0;
static int completed = 0;

static void waiter(void *arg)
{
    int id = *(int *)arg;

    if (fiber_mutex_lock(mutex) != 0)
        return;

    while (!ready)
    {
        if (fiber_cond_wait(condition, mutex) != 0)
            return;
    }

    printf("Waiter %d awakened\n", id);
    completed++;

    fiber_mutex_unlock(mutex);
}

static void signaler(void *arg)
{
    (void)arg;

    if (fiber_mutex_lock(mutex) != 0)
        return;

    ready = 1;
    fiber_cond_broadcast(condition);

    fiber_mutex_unlock(mutex);
}

int main(void)
{
    fiber_t *waiters[WAITERS];
    fiber_t *signal_fiber;
    int ids[WAITERS] = {1, 2, 3};

    if (fiber_init() != 0 ||
        fiber_mutex_create(&mutex) != 0 ||
        fiber_cond_create(&condition) != 0)
        return 1;

    for (int i = 0; i < WAITERS; i++)
    {
        if (fiber_create(&waiters[i], waiter, &ids[i]) != 0)
            return 1;
    }

    if (fiber_create(&signal_fiber, signaler, NULL) != 0)
        return 1;

    if (fiber_run() != 0 || completed != WAITERS)
        return 1;

    if (fiber_cond_destroy(condition) != 0 ||
        fiber_mutex_destroy(mutex) != 0)
        return 1;

    printf("PASS: Condition-variable broadcast\n");
    return 0;
}
