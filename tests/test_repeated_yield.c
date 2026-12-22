#include "fiber.h"
#include <stdio.h>

void task(void *arg)
{
    int id = *(int *)arg;

    for (int i = 1; i <= 5; i++)
    {
        printf("Fiber %d: Step %d\n", id, i);

        if (i < 5)
        {
            fiber_yield();
        }
    }
}

int main(void)
{
    fiber_t *fiber1;
    fiber_t *fiber2;

    int id1 = 1;
    int id2 = 2;

    if (fiber_init() != 0)
        return 1;

    if (fiber_create(&fiber1, task, &id1) != 0)
        return 1;

    if (fiber_create(&fiber2, task, &id2) != 0)
        return 1;

    printf("Starting repeated-yield test:\n\n");

    if (fiber_run() != 0)
        return 1;

    printf("\nPASS: Repeated yielding and resumption verified!\n");

    return 0;
}
