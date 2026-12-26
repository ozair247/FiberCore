#include "fiber.h"
#include <stdio.h>

#define ITEMS 5

static fiber_sem_t *empty_slots;
static fiber_sem_t *full_slots;

static int buffer;

static void producer(void *arg)
{
    (void)arg;

    for (int i = 1; i <= ITEMS; i++)
    {
        fiber_sem_wait(empty_slots);

        buffer = i;
        printf("Producer produced: %d\n", buffer);

        fiber_sem_post(full_slots);
    }
}

static void consumer(void *arg)
{
    (void)arg;

    for (int i = 1; i <= ITEMS; i++)
    {
        fiber_sem_wait(full_slots);

        int item = buffer;
        printf("Consumer consumed: %d\n", item);

        fiber_sem_post(empty_slots);
    }
}

int main(void)
{
    fiber_t *producer_fiber;
    fiber_t *consumer_fiber;

    if (fiber_init() != 0)
        return 1;

    if (fiber_sem_create(&empty_slots, 1) != 0 ||
        fiber_sem_create(&full_slots, 0) != 0)
        return 1;

    if (fiber_create(&producer_fiber, producer, NULL) != 0 ||
        fiber_create(&consumer_fiber, consumer, NULL) != 0)
        return 1;

    if (fiber_run() != 0)
        return 1;

    if (fiber_sem_destroy(empty_slots) != 0 ||
        fiber_sem_destroy(full_slots) != 0)
        return 1;

    printf("Producer-consumer demonstration completed.\n");

    return 0;
}
