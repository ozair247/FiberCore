#include "fiber.h"
#include <stdio.h>

void task(void *arg)
{
    (void)arg;

    if (fiber_self() == NULL)
    {
        printf("FAIL: fiber_self returned NULL\n");
        return;
    }

    printf("PASS: Fiber successfully identified itself!\n");
}

int main(void)
{
    fiber_t *fiber;

    if (fiber_init() != 0)
        return 1;

    if (fiber_create(&fiber, task, NULL) != 0)
        return 1;

    if (fiber_run() != 0)
        return 1;

    return 0;
}
