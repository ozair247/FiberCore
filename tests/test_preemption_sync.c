#include "fiber.h"

#include <stdio.h>

#define ITERATIONS 5
#define SPIN_WORK 5000000UL

static fiber_mutex_t *test_mutex;

static volatile unsigned long shared_counter = 0;
static volatile unsigned long spin_counter = 0;

static void worker(void *arg)
{
    (void)arg;

    for (int i = 0; i < ITERATIONS; i++)
    {
        if (fiber_mutex_lock(test_mutex) == -1)
        {
            printf("FAIL: Mutex lock failed\n");
            return;
        }

        /* Simulate CPU-intensive work while holding the mutex. */
        for (unsigned long j = 0; j < SPIN_WORK; j++)
            spin_counter++;

        shared_counter++;

        if (fiber_mutex_unlock(test_mutex) == -1)
        {
            printf("FAIL: Mutex unlock failed\n");
            return;
        }
    }
}

int main(void)
{
    fiber_t *first;
    fiber_t *second;

    if (fiber_init() == -1)
        return 1;

    if (fiber_mutex_create(&test_mutex) == -1)
        return 1;

    if (fiber_create(&first, worker, NULL) == -1)
        return 1;

    if (fiber_create(&second, worker, NULL) == -1)
        return 1;

    if (fiber_run() == -1)
    {
        printf("FAIL: Scheduler failed\n");
        return 1;
    }

    printf("Expected counter: %d\n", ITERATIONS * 2);
    printf("Actual counter: %lu\n", shared_counter);

    if (shared_counter != ITERATIONS * 2)
    {
        printf("FAIL: Synchronization under preemption\n");
        return 1;
    }

    if (fiber_mutex_destroy(test_mutex) == -1)
    {
        printf("FAIL: Mutex destruction failed\n");
        return 1;
    }

    printf("PASS: Mutex synchronization under timer preemption.\n");

    return 0;
}
