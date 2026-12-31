#include "fiber.h"

#include <stdio.h>
#include <sys/time.h>

static int first_completed = 0;
static int second_completed = 0;

static void first_worker(void *arg)
{
    (void)arg;
    first_completed = 1;
}

static void second_worker(void *arg)
{
    (void)arg;
    second_completed = 1;
}

static int timer_is_active(void)
{
    struct itimerval timer;

    if (getitimer(ITIMER_REAL, &timer) == -1)
        return 0;

    return timer.it_value.tv_sec > 0 ||
           timer.it_value.tv_usec > 0;
}

int main(void)
{
    fiber_t *first;
    fiber_t *second;
    struct itimerval previous_timer;
    struct itimerval test_timer = {0};

    if (fiber_init() == -1)
        return 1;

    /* Save the existing process timer. */
    if (getitimer(ITIMER_REAL, &previous_timer) == -1)
        return 1;

    /* Install a timer that FiberCore must preserve. */
    test_timer.it_value.tv_sec = 30;

    if (setitimer(ITIMER_REAL, &test_timer, NULL) == -1)
        return 1;

    /* First scheduler run. */
    if (fiber_create(&first, first_worker, NULL) == -1)
        goto fail;

    if (fiber_run() == -1)
        goto fail;

    if (!first_completed)
        goto fail;

    if (!timer_is_active())
    {
        printf("FAIL: Timer was not restored after first run\n");
        goto fail;
    }

    printf("PASS: First scheduler run completed and timer was restored.\n");

    /* Second scheduler run. */
    if (fiber_create(&second, second_worker, NULL) == -1)
        goto fail;

    if (fiber_run() == -1)
        goto fail;

    if (!second_completed)
        goto fail;

    if (!timer_is_active())
    {
        printf("FAIL: Timer was not restored after second run\n");
        goto fail;
    }

    printf("PASS: Second scheduler run completed and timer was restored.\n");

    /* Restore the timer that existed before this test. */
    if (setitimer(ITIMER_REAL, &previous_timer, NULL) == -1)
        return 1;

    printf("PASS: Repeated scheduler runs and timer restoration verified.\n");

    return 0;

fail:
    setitimer(ITIMER_REAL, &previous_timer, NULL);
    printf("FAIL: Scheduler lifecycle test failed.\n");
    return 1;
}
