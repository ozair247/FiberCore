#include "fiber.h"
#include <stdio.h>

#define FIBER_COUNT 10

void task(void *arg)
{
    int id = *(int *)arg;

    printf("Fiber %d executed\n", id);
}

int main(void)
{
    fiber_t *fibers[FIBER_COUNT];
    int ids[FIBER_COUNT];

    if (fiber_init() != 0)
        return 1;

    for (int i = 0; i < FIBER_COUNT; i++)
    {
        ids[i] = i + 1;

        if (fiber_create(&fibers[i], task, &ids[i]) != 0)
        {
            printf("FAIL: Could not create fiber %d\n", i + 1);
            return 1;
        }
    }

    printf("Running 10 fibers:\n\n");

    if (fiber_run() != 0)
        return 1;

    printf("\nPASS: All 10 fibers executed successfully!\n");

    return 0;
}
