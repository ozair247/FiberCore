#include "fiber.h"
#include <stdio.h>

static fiber_sem_t *sem;
static int sequence[2];
static int index = 0;

static void consumer(void *arg)
{
    (void)arg;

    if (fiber_sem_wait(sem) != 0)
        return;

    sequence[index++] = 2;
}

static void producer(void *arg)
{
    (void)arg;

    sequence[index++] = 1;

    fiber_sem_post(sem);
}

int main(void)
{
    fiber_t *a;
    fiber_t *b;

    if (fiber_init() != 0 ||
        fiber_sem_create(&sem, 0) != 0)
        return 1;

    if (fiber_create(&a, consumer, NULL) != 0 ||
        fiber_create(&b, producer, NULL) != 0)
        return 1;

    if (fiber_run() != 0)
        return 1;

    if (index != 2 ||
        sequence[0] != 1 ||
        sequence[1] != 2)
    {
        printf("FAIL: Semaphore synchronization incorrect\n");
        return 1;
    }

    if (fiber_sem_destroy(sem) != 0)
        return 1;

    printf("PASS: Semaphore blocking and waking\n");
    return 0;
}
