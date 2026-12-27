#include "fiber.h"
#include <stdio.h>

static fiber_sem_t *sem;
static int awakened = 0;

static void waiting_fiber(void *arg)
{
    (void)arg;

    if (fiber_sem_wait(sem) == 0)
        awakened = 1;
}

int main(void)
{
    fiber_t *fiber;

    if (fiber_init() != 0 ||
        fiber_sem_create(&sem, 0) != 0)
        return 1;

    if (fiber_create(&fiber, waiting_fiber, NULL) != 0)
        return 1;

    /* No fiber is runnable because the only fiber is blocked. */
    if (fiber_run() != -1)
    {
        printf("FAIL: Scheduler did not detect blocked fibers\n");
        return 1;
    }

    /* Wake the blocked fiber externally, then run the scheduler again. */
    if (fiber_sem_post(sem) != 0)
        return 1;

    if (fiber_run() != 0 || !awakened)
    {
        printf("FAIL: Scheduler could not resume a previously blocked fiber\n");
        return 1;
    }

    if (fiber_sem_destroy(sem) != 0)
        return 1;

    printf("PASS: Scheduler detects blocked state and resumes after wake-up\n");
    return 0;
}
