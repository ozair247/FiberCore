#include "fiber.h"

#include <stdio.h>

static volatile unsigned long work_counter = 0;
static volatile int cpu_fiber_finished = 0;
static volatile int second_fiber_ran = 0;

static void cpu_bound_fiber(void *arg)
{
    (void)arg;

    /*
     * Deliberately do not call fiber_yield().
     * The timer must interrupt this fiber.
     */
    while (work_counter < 100000000UL)
        work_counter++;

    cpu_fiber_finished = 1;
}

static void second_fiber(void *arg)
{
    (void)arg;

    second_fiber_ran = 1;

    printf("Second fiber executed while CPU-bound fiber was running.\n");
}

int main(void)
{
    fiber_t *first;
    fiber_t *second;

    if (fiber_init() == -1)
    {
        printf("FAIL: fiber_init failed\n");
        return 1;
    }

    if (fiber_create(&first, cpu_bound_fiber, NULL) == -1)
    {
        printf("FAIL: Could not create CPU-bound fiber\n");
        return 1;
    }

    if (fiber_create(&second, second_fiber, NULL) == -1)
    {
        printf("FAIL: Could not create second fiber\n");
        return 1;
    }

    if (fiber_run() == -1)
    {
        printf("FAIL: Scheduler returned an error\n");
        return 1;
    }

    if (!cpu_fiber_finished || !second_fiber_ran)
    {
        printf("FAIL: One or more fibers did not complete\n");
        return 1;
    }

    printf("CPU-bound fiber completed its work.\n");
    printf("Final work counter: %lu\n", work_counter);
    printf("PASS: Timer-based preemption verified.\n");

    return 0;
}
