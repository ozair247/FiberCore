#include "fiber.h"
#include <stdio.h>

#define WAITERS 3

static fiber_mutex_t *mutex;
static int sequence[WAITERS + 1];
static int sequence_index = 0;
static int test_failed = 0;

static void owner(void *arg)
{
    (void)arg;

    if (fiber_mutex_lock(mutex) != 0)
    {
        test_failed = 1;
        return;
    }

    sequence[sequence_index++] = 0;

    /* Let all other fibers reach the mutex and block. */
    fiber_yield();

    if (fiber_mutex_unlock(mutex) != 0)
        test_failed = 1;
}

static void waiter(void *arg)
{
    int id = *(int *)arg;

    if (fiber_mutex_lock(mutex) != 0)
    {
        test_failed = 1;
        return;
    }

    sequence[sequence_index++] = id;

    if (fiber_mutex_unlock(mutex) != 0)
        test_failed = 1;
}

int main(void)
{
    fiber_t *owner_fiber;
    fiber_t *waiters[WAITERS];
    int ids[WAITERS] = {1, 2, 3};

    if (fiber_init() != 0 ||
        fiber_mutex_create(&mutex) != 0)
        return 1;

    if (fiber_create(&owner_fiber, owner, NULL) != 0)
        return 1;

    for (int i = 0; i < WAITERS; i++)
    {
        if (fiber_create(&waiters[i], waiter, &ids[i]) != 0)
            return 1;
    }

    if (fiber_run() != 0 || test_failed ||
        sequence_index != WAITERS + 1)
        return 1;

    for (int i = 0; i <= WAITERS; i++)
    {
        if (sequence[i] != i)
        {
            printf("FAIL: Mutex waiters were not served FIFO\n");
            return 1;
        }
    }

    if (fiber_mutex_destroy(mutex) != 0)
        return 1;

    printf("PASS: Mutex ownership and FIFO order with multiple waiters\n");
    return 0;
}
