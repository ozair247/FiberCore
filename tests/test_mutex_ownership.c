#include "fiber.h"
#include <stdio.h>

static fiber_mutex_t *mutex;
static int invalid_unlock_result = 0;
static int owner_unlocked = 0;

static void owner(void *arg)
{
    (void)arg;

    if (fiber_mutex_lock(mutex) != 0)
        return;

    fiber_yield();

    owner_unlocked = (fiber_mutex_unlock(mutex) == 0);
}

static void non_owner(void *arg)
{
    (void)arg;

    invalid_unlock_result = fiber_mutex_unlock(mutex);
}

int main(void)
{
    fiber_t *a;
    fiber_t *b;

    if (fiber_init() != 0 ||
        fiber_mutex_create(&mutex) != 0)
        return 1;

    if (fiber_create(&a, owner, NULL) != 0 ||
        fiber_create(&b, non_owner, NULL) != 0)
        return 1;

    if (fiber_run() != 0)
        return 1;

    if (invalid_unlock_result != -1 || !owner_unlocked)
    {
        printf("FAIL: Mutex ownership protection\n");
        return 1;
    }

    if (fiber_mutex_destroy(mutex) != 0)
        return 1;

    printf("PASS: Mutex ownership protection\n");
    return 0;
}
