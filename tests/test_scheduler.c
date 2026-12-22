#include "fiber.h"
#include <stdio.h>

/* Fiber A */
void fiber_A(void *arg)
{
    (void)arg;

    printf("A1\n");
    fiber_yield();

    printf("A2\n");
    fiber_yield();

    printf("A3\n");
}

/* Fiber B */
void fiber_B(void *arg)
{
    (void)arg;

    printf("B1\n");
    fiber_yield();

    printf("B2\n");
    fiber_yield();

    printf("B3\n");
}

/* Fiber C */
void fiber_C(void *arg)
{
    (void)arg;

    printf("C1\n");
    fiber_yield();

    printf("C2\n");
    fiber_yield();

    printf("C3\n");
}

int main(void)
{
    fiber_t *a;
    fiber_t *b;
    fiber_t *c;

    if (fiber_init() != 0)
    {
        printf("Initialization failed!\n");
        return 1;
    }

    fiber_create(&a, fiber_A, NULL);
    fiber_create(&b, fiber_B, NULL);
    fiber_create(&c, fiber_C, NULL);

    printf("Starting Round Robin Scheduler:\n");

    if (fiber_run() != 0)
    {
        printf("Scheduler failed!\n");
        return 1;
    }

    printf("All fibers completed!\n");

    return 0;
}
