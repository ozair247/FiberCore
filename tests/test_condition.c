#include "fiber.h"
#include <stdio.h>

static fiber_mutex_t *mutex;
static fiber_cond_t *condition;

static int ready = 0;
static int completed = 0;

static void waiter(void *arg)
{
    (void)arg;

    if (fiber_mutex_lock(mutex) != 0)
        return;

    while (!ready)
    {
        if (fiber_cond_wait(condition, mutex) != 0)
            return;
    }

    completed = 1;

    fiber_mutex_unlock(mutex);
}

static void signaler(void *arg)
{
    (void)arg;

    if (fiber_mutex_lock(mutex) != 0)
        return;

    ready = 1;

    fiber_cond_signal(condition);

    fiber_mutex_unlock(mutex);
}

int main(void)
{
    fiber_t *a;
    fiber_t *b;

    if (fiber_init() != 0 ||
        fiber_mutex_create(&mutex) != 0 ||
        fiber_cond_create(&condition) != 0)
        return 1;

    if (fiber_create(&a, waiter, NULL) != 0 ||
        fiber_create(&b, signaler, NULL) != 0)
        return 1;

    if (fiber_run() != 0)
        return 1;

    if (!completed)
    {
        printf("FAIL: Condition variable did not wake waiter\n");
        return 1;
    }

    if (fiber_cond_destroy(condition) != 0 ||
        fiber_mutex_destroy(mutex) != 0)
        return 1;

    printf("PASS: Condition-variable wait and signal\n");
    return 0;
}
