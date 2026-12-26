#include "fiber.h"
#include <stdio.h>

#define WAITERS 3

static fiber_sem_t *sem;
static int wake_order[WAITERS];
static int wake_count = 0;
static int test_failed = 0;

static void consumer(void *arg)
{
    int id = *(int *)arg;

    if (fiber_sem_wait(sem) != 0)
    {
        test_failed = 1;
        return;
    }

    wake_order[wake_count++] = id;
}

static void producer(void *arg)
{
    (void)arg;

    for (int i = 0; i < WAITERS; i++)
    {
        if (fiber_sem_post(sem) != 0)
            test_failed = 1;
    }
}

int main(void)
{
    fiber_t *consumers[WAITERS];
    fiber_t *producer_fiber;
    int ids[WAITERS] = {1, 2, 3};

    if (fiber_init() != 0 ||
        fiber_sem_create(&sem, 0) != 0)
        return 1;

    for (int i = 0; i < WAITERS; i++)
    {
        if (fiber_create(&consumers[i], consumer, &ids[i]) != 0)
            return 1;
    }

    if (fiber_create(&producer_fiber, producer, NULL) != 0)
        return 1;

    if (fiber_run() != 0 || test_failed || wake_count != WAITERS)
        return 1;

    for (int i = 0; i < WAITERS; i++)
    {
        if (wake_order[i] != ids[i])
        {
            printf("FAIL: Semaphore waiters were not awakened FIFO\n");
            return 1;
        }
    }

    if (fiber_sem_destroy(sem) != 0)
        return 1;

    printf("PASS: Multiple semaphore waiters awakened in FIFO order\n");
    return 0;
}
