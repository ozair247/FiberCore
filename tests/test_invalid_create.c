#include "fiber.h"
#include <stdio.h>

void task(void *arg)
{
    (void)arg;
}

int main(void)
{
    fiber_t *fiber = NULL;

    /* Creating before initialization must fail */
    if (fiber_create(&fiber, task, NULL) != -1)
    {
        printf("FAIL: Creation before initialization was accepted\n");
        return 1;
    }

    if (fiber_init() != 0)
        return 1;

    /* NULL output pointer must fail */
    if (fiber_create(NULL, task, NULL) != -1)
    {
        printf("FAIL: NULL output pointer was accepted\n");
        return 1;
    }

    /* NULL function must fail */
    if (fiber_create(&fiber, NULL, NULL) != -1)
    {
        printf("FAIL: NULL function was accepted\n");
        return 1;
    }

    printf("PASS: Invalid fiber creation requests rejected!\n");

    return 0;
}
