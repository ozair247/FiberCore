#include "fiber.h"
#include <stdio.h>

void first_task(void *arg)
{
    (void)arg;

    printf("Fiber 1: Before exit\n");

    fiber_exit();

    /* This statement must never execute */
    printf("ERROR: Fiber 1 continued after exit!\n");
}

void second_task(void *arg)
{
    (void)arg;

    printf("Fiber 2: Executing normally\n");
}

int main(void)
{
    fiber_t *a;
    fiber_t *b;

    if (fiber_init() != 0)
        return 1;

    if (fiber_create(&a, first_task, NULL) != 0)
        return 1;

    if (fiber_create(&b, second_task, NULL) != 0)
        return 1;

    if (fiber_run() != 0)
        return 1;

    printf("PASS: Explicit fiber termination verified!\n");

    return 0;
}
