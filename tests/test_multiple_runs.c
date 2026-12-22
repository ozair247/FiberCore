#include "fiber.h"
#include <stdio.h>

void first_task(void *arg)
{
    printf("First run: Fiber %d executing\n", *(int *)arg);
}

void second_task(void *arg)
{
    printf("Second run: Fiber %d executing\n", *(int *)arg);
}

int main(void)
{
    fiber_t *fiber;
    int first = 1;
    int second = 2;

    if (fiber_init() != 0)
        return 1;

    printf("Starting first scheduler run:\n");

    if (fiber_create(&fiber, first_task, &first) != 0)
        return 1;

    if (fiber_run() != 0)
        return 1;

    printf("\nStarting second scheduler run:\n");

    if (fiber_create(&fiber, second_task, &second) != 0)
        return 1;

    if (fiber_run() != 0)
        return 1;

    printf("\nPASS: Multiple scheduler runs completed successfully!\n");

    return 0;
}
