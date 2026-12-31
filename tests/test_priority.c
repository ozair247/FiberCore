#include "fiber.h"

#include <stdio.h>

#define FIBER_COUNT 4

static int execution_order[FIBER_COUNT];
static int execution_count = 0;

static void priority_worker(void *arg)
{
    int id = *(int *)arg;

    execution_order[execution_count++] = id;
}

int main(void)
{
    fiber_t *fibers[FIBER_COUNT];
    int ids[FIBER_COUNT] = {1, 2, 3, 4};

    if (fiber_init() != 0)
    {
        printf("FAIL: Fiber initialization\n");
        return 1;
    }

    for (int i = 0; i < FIBER_COUNT; i++)
    {
        if (fiber_create(&fibers[i], priority_worker, &ids[i]) != 0)
        {
            printf("FAIL: Fiber creation\n");
            return 1;
        }
    }

    /* Fiber 1: LOW, Fibers 2 and 4: NORMAL, Fiber 3: HIGH. */
    if (fiber_set_priority(fibers[0], FIBER_PRIORITY_LOW) != 0 ||
        fiber_set_priority(fibers[1], FIBER_PRIORITY_NORMAL) != 0 ||
        fiber_set_priority(fibers[2], FIBER_PRIORITY_HIGH) != 0 ||
        fiber_set_priority(fibers[3], FIBER_PRIORITY_NORMAL) != 0)
    {
        printf("FAIL: Setting priorities\n");
        return 1;
    }

    /* Verify that the priority getter returns the assigned value. */
    fiber_priority_t priority;

    if (fiber_get_priority(fibers[2], &priority) != 0 ||
        priority != FIBER_PRIORITY_HIGH)
    {
        printf("FAIL: Reading fiber priority\n");
        return 1;
    }

    /* Invalid priority must be rejected. */
    if (fiber_set_priority(fibers[0], (fiber_priority_t)3) != -1)
    {
        printf("FAIL: Invalid priority was accepted\n");
        return 1;
    }

    if (fiber_run() != 0)
    {
        printf("FAIL: Scheduler execution\n");
        return 1;
    }

    printf("Execution order: ");

    for (int i = 0; i < execution_count; i++)
        printf("%d ", execution_order[i]);

    printf("\n");

    /*
     * Expected:
     * 3 = HIGH
     * 2 = NORMAL (created first)
     * 4 = NORMAL (created second)
     * 1 = LOW
     */
    if (execution_count != FIBER_COUNT ||
        execution_order[0] != 3 ||
        execution_order[1] != 2 ||
        execution_order[2] != 4 ||
        execution_order[3] != 1)
    {
        printf("FAIL: Priority scheduling or FIFO ordering\n");
        return 1;
    }

    printf("PASS: Priority scheduling and FIFO ordering\n");
    return 0;
}
