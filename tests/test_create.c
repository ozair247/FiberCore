#include "fiber_internal.h"
#include <stdio.h>
#include <stdlib.h>

void sample_function(void *arg)
{
    (void)arg;
}

int main(void)
{
    fiber_t *first = NULL;
    fiber_t *second = NULL;

    if (fiber_init() != 0)
    {
        printf("FAIL: Initialization\n");
        return 1;
    }

    if (fiber_create(&first, sample_function, NULL) != 0)
    {
        printf("FAIL: First fiber creation\n");
        return 1;
    }

    if (fiber_create(&second, sample_function, NULL) != 0)
    {
        printf("FAIL: Second fiber creation\n");
        return 1;
    }

    if (first == second)
    {
        printf("FAIL: Fibers have the same address\n");
        return 1;
    }

    if (first->stack == NULL || second->stack == NULL)
    {
        printf("FAIL: Stack allocation\n");
        return 1;
    }

    if (first->stack == second->stack)
    {
        printf("FAIL: Fibers share the same stack\n");
        return 1;
    }

    if (first->state != FIBER_READY ||
        second->state != FIBER_READY)
    {
        printf("FAIL: Fiber state\n");
        return 1;
    }

    if (first->id == second->id)
    {
        printf("FAIL: Fiber IDs are not unique\n");
        return 1;
    }

    if (ready_queue.count != 2)
    {
        printf("FAIL: Ready queue insertion\n");
        return 1;
    }

    printf("PASS: Fiber creation tests completed successfully!\n");

    /* Clean up test allocations */
    fiber_t *fiber;

    while ((fiber = queue_pop(&ready_queue)) != NULL)
    {
        free(fiber->stack);
        free(fiber);
    }

    return 0;
}
