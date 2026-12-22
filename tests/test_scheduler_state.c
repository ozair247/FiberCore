#include "fiber_internal.h"
#include <stdio.h>

void task(void *arg)
{
    int id = *(int *)arg;

    printf("Fiber %d executing\n", id);

    fiber_yield();

    printf("Fiber %d finishing\n", id);
}

int main(void)
{
    fiber_t *a;
    fiber_t *b;

    int id1 = 1;
    int id2 = 2;

    if (fiber_init() != 0)
        return 1;

    if (fiber_create(&a, task, &id1) != 0)
        return 1;

    if (fiber_create(&b, task, &id2) != 0)
        return 1;

    if (ready_queue.count != 2)
    {
        printf("FAIL: Incorrect initial ready queue\n");
        return 1;
    }

    if (fiber_run() != 0)
    {
        printf("FAIL: Scheduler execution\n");
        return 1;
    }

    if (ready_queue.count != 0 ||
        finished_queue.count != 0 ||
        current_fiber != NULL)
    {
        printf("FAIL: Incorrect final scheduler state\n");
        return 1;
    }

    printf("PASS: Scheduler state and cleanup verified!\n");

    return 0;
}
