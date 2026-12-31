#include "fiber.h"

#include <stdio.h>

static int low_fiber_ran = 0;
static int high_fiber_finished = 0;
static int low_ran_before_high_finished = 0;

static void low_worker(void *arg)
{
    (void)arg;

    low_fiber_ran = 1;

    if (!high_fiber_finished)
        low_ran_before_high_finished = 1;
}

static void high_worker(void *arg)
{
    (void)arg;

    /* Keep yielding so the LOW-priority fiber must wait. */
    for (int i = 0; i < 10; i++)
        fiber_yield();

    high_fiber_finished = 1;
}

int main(void)
{
    fiber_t *low_fiber;
    fiber_t *high_fiber;

    if (fiber_init() != 0)
    {
        printf("FAIL: Fiber initialization\n");
        return 1;
    }

    if (fiber_create(&low_fiber, low_worker, NULL) != 0 ||
        fiber_create(&high_fiber, high_worker, NULL) != 0)
    {
        printf("FAIL: Fiber creation\n");
        return 1;
    }

    if (fiber_set_priority(low_fiber, FIBER_PRIORITY_LOW) != 0 ||
        fiber_set_priority(high_fiber, FIBER_PRIORITY_HIGH) != 0)
    {
        printf("FAIL: Setting priorities\n");
        return 1;
    }

    if (fiber_run() != 0)
    {
        printf("FAIL: Scheduler execution\n");
        return 1;
    }

    if (!low_fiber_ran)
    {
        printf("FAIL: LOW-priority fiber never executed\n");
        return 1;
    }

    if (!low_ran_before_high_finished)
    {
        printf("FAIL: Priority aging did not prevent starvation\n");
        return 1;
    }

    printf("PASS: LOW-priority fiber executed before HIGH-priority fiber finished\n");
    printf("PASS: Priority aging prevents starvation in this workload\n");

    return 0;
}
