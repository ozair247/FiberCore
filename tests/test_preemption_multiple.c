#include "fiber.h"

#include <stdio.h>

#define FIBER_COUNT 3
#define WORK_LIMIT 100000000UL

static volatile int started[FIBER_COUNT] = {0};
static volatile int finished[FIBER_COUNT] = {0};
static volatile int interleaved[FIBER_COUNT] = {0};

static void cpu_worker(void *arg)
{
    int id = *(int *)arg;

    started[id] = 1;

    for (volatile unsigned long i = 0; i < WORK_LIMIT; i++)
    {
        int other;

        for (other = 0; other < FIBER_COUNT; other++)
        {
            if (other != id && started[other])
                interleaved[id] = 1;
        }
    }

    finished[id] = 1;
}

int main(void)
{
    fiber_t *fibers[FIBER_COUNT];
    int ids[FIBER_COUNT] = {0, 1, 2};
    int i;

    if (fiber_init() == -1)
        return 1;

    for (i = 0; i < FIBER_COUNT; i++)
    {
        if (fiber_create(&fibers[i], cpu_worker, &ids[i]) == -1)
            return 1;
    }

    if (fiber_run() == -1)
    {
        printf("FAIL: Scheduler failed\n");
        return 1;
    }

    for (i = 0; i < FIBER_COUNT; i++)
    {
        if (!finished[i])
        {
            printf("FAIL: Fiber %d did not finish\n", i);
            return 1;
        }

        if (!interleaved[i])
        {
            printf("FAIL: Fiber %d did not experience preemption\n", i);
            return 1;
        }
    }

    printf("All three CPU-bound fibers completed.\n");
    printf("All three fibers experienced interleaved execution.\n");
    printf("PASS: Multiple-fiber timer preemption verified.\n");

    return 0;
}
