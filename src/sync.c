#include "fiber_internal.h"

#include <stdlib.h>
#include <limits.h>

void fiber_wait_queue_init(fiber_wait_queue_t *queue)
{
    queue->head = NULL;
    queue->tail = NULL;
    queue->count = 0;
}

void fiber_wait_queue_push(fiber_wait_queue_t *queue, fiber_t *fiber)
{
    fiber->wait_next = NULL;

    if (queue->head == NULL)
    {
        queue->head = fiber;
        queue->tail = fiber;
    }
    else
    {
        queue->tail->wait_next = fiber;
        queue->tail = fiber;
    }

    queue->count++;
}

fiber_t *fiber_wait_queue_pop(fiber_wait_queue_t *queue)
{
    if (queue->head == NULL)
        return NULL;

    fiber_t *fiber = queue->head;

    queue->head = fiber->wait_next;

    if (queue->head == NULL)
        queue->tail = NULL;

    fiber->wait_next = NULL;
    queue->count--;

    return fiber;
}

int fiber_block_current(fiber_wait_queue_t *queue)
{
    if (queue == NULL || current_fiber == NULL)
        return -1;

    if (current_fiber->state != FIBER_RUNNING)
        return -1;

    fiber_wait_queue_push(queue, current_fiber);

    current_fiber->state = FIBER_BLOCKED;
    blocked_count++;

    if (swapcontext(&current_fiber->context,
                    &scheduler_context) == -1)
        abort();

    return 0;
}

fiber_t *fiber_wake_one(fiber_wait_queue_t *queue)
{
    if (queue == NULL || queue->head == NULL)
        return NULL;

    fiber_t *fiber = fiber_wait_queue_pop(queue);

    if (blocked_count == 0)
        abort();

    blocked_count--;

    fiber->state = FIBER_READY;
    queue_push(&ready_queue, fiber);

    return fiber;
}

void fiber_wake_all(fiber_wait_queue_t *queue)
{
    while (queue != NULL && queue->head != NULL)
        fiber_wake_one(queue);
}

struct fiber_mutex
{
    int locked;
    fiber_t *owner;
    fiber_wait_queue_t waiters;
};

struct fiber_sem
{
    unsigned int value;
    fiber_wait_queue_t waiters;
};

struct fiber_cond
{
    fiber_wait_queue_t waiters;
};

int fiber_mutex_create(fiber_mutex_t **mutex)
{
    if (mutex == NULL)
        return -1;

    fiber_mutex_t *new_mutex = malloc(sizeof(fiber_mutex_t));

    if (new_mutex == NULL)
        return -1;

    new_mutex->locked = 0;
    new_mutex->owner = NULL;

    fiber_wait_queue_init(&new_mutex->waiters);

    *mutex = new_mutex;
    return 0;
}

int fiber_mutex_lock(fiber_mutex_t *mutex)
{
    if (mutex == NULL || current_fiber == NULL)
        return -1;

    if (!mutex->locked)
    {
        mutex->locked = 1;
        mutex->owner = current_fiber;
        return 0;
    }

    if (mutex->owner == current_fiber)
        return -1;

    if (fiber_block_current(&mutex->waiters) == -1)
        return -1;

    return 0;
}

int fiber_mutex_unlock(fiber_mutex_t *mutex)
{
    if (mutex == NULL || current_fiber == NULL)
        return -1;

    if (!mutex->locked || mutex->owner != current_fiber)
        return -1;

    fiber_t *next_owner = mutex->waiters.head;

    if (next_owner != NULL)
    {
        mutex->owner = next_owner;
        mutex->locked = 1;
        fiber_wake_one(&mutex->waiters);
    }
    else
    {
        mutex->owner = NULL;
        mutex->locked = 0;
    }

    return 0;
}

int fiber_mutex_destroy(fiber_mutex_t *mutex)
{
    if (mutex == NULL)
        return -1;

    if (mutex->locked || mutex->waiters.count > 0)
        return -1;

    free(mutex);
    return 0;
}

int fiber_sem_create(fiber_sem_t **sem, unsigned int initial_value)
{
    if (sem == NULL)
        return -1;

    fiber_sem_t *new_sem = malloc(sizeof(fiber_sem_t));

    if (new_sem == NULL)
        return -1;

    new_sem->value = initial_value;
    fiber_wait_queue_init(&new_sem->waiters);

    *sem = new_sem;
    return 0;
}

int fiber_sem_wait(fiber_sem_t *sem)
{
    if (sem == NULL || current_fiber == NULL)
        return -1;

    if (sem->value > 0)
    {
        sem->value--;
        return 0;
    }

    return fiber_block_current(&sem->waiters);
}

int fiber_sem_post(fiber_sem_t *sem)
{
    if (sem == NULL)
        return -1;

    if (sem->waiters.head != NULL)
    {
        fiber_wake_one(&sem->waiters);
        return 0;
    }

    if (sem->value == UINT_MAX)
        return -1;

    sem->value++;
    return 0;
}

int fiber_sem_destroy(fiber_sem_t *sem)
{
    if (sem == NULL)
        return -1;

    if (sem->waiters.count > 0)
        return -1;

    free(sem);
    return 0;
}

int fiber_cond_create(fiber_cond_t **cond)
{
    if (cond == NULL)
        return -1;

    fiber_cond_t *new_cond = malloc(sizeof(fiber_cond_t));

    if (new_cond == NULL)
        return -1;

    fiber_wait_queue_init(&new_cond->waiters);

    *cond = new_cond;
    return 0;
}

int fiber_cond_wait(fiber_cond_t *cond, fiber_mutex_t *mutex)
{
    if (cond == NULL || mutex == NULL || current_fiber == NULL)
        return -1;

    if (!mutex->locked || mutex->owner != current_fiber)
        return -1;

    if (fiber_mutex_unlock(mutex) == -1)
        return -1;

    if (fiber_block_current(&cond->waiters) == -1)
        return -1;

    return fiber_mutex_lock(mutex);
}

int fiber_cond_signal(fiber_cond_t *cond)
{
    if (cond == NULL)
        return -1;

    fiber_wake_one(&cond->waiters);
    return 0;
}

int fiber_cond_broadcast(fiber_cond_t *cond)
{
    if (cond == NULL)
        return -1;

    fiber_wake_all(&cond->waiters);
    return 0;
}

int fiber_cond_destroy(fiber_cond_t *cond)
{
    if (cond == NULL)
        return -1;

    if (cond->waiters.count > 0)
        return -1;

    free(cond);
    return 0;
}
