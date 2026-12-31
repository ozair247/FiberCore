#ifndef FIBER_H
#define FIBER_H

#include <stddef.h>

/*
 * FiberCore: User-Level Threading Library
 * Core public interface
 */

/* Fiber execution states */
typedef enum
{
    FIBER_READY,
    FIBER_RUNNING,
    FIBER_BLOCKED,
    FIBER_FINISHED
} fiber_state_t;

/* Fiber scheduling priorities */
typedef enum
{
    FIBER_PRIORITY_LOW = 0,
    FIBER_PRIORITY_NORMAL = 1,
    FIBER_PRIORITY_HIGH = 2
} fiber_priority_t;

/* Function executed by a fiber */
typedef void (*fiber_func_t)(void *arg);

/* Opaque fiber structure */
typedef struct fiber fiber_t;

/* Initialize the FiberCore library */
int fiber_init(void);

/* Create a new fiber */
int fiber_create(fiber_t **fiber,
                 fiber_func_t function,
                 void *arg);

/* Start the scheduler */
int fiber_run(void);

/* Voluntarily yield CPU control */
void fiber_yield(void);

/* Terminate the currently running fiber */
void fiber_exit(void);

/* Set or retrieve a fiber's scheduling priority */
int fiber_set_priority(fiber_t *fiber, fiber_priority_t priority);
int fiber_get_priority(fiber_t *fiber, fiber_priority_t *priority);

/* Get the currently executing fiber */
fiber_t *fiber_self(void);

/* Opaque synchronization structures */
typedef struct fiber_mutex fiber_mutex_t;
typedef struct fiber_sem fiber_sem_t;
typedef struct fiber_cond fiber_cond_t;

/* Mutex operations */
int fiber_mutex_create(fiber_mutex_t **mutex);
int fiber_mutex_lock(fiber_mutex_t *mutex);
int fiber_mutex_unlock(fiber_mutex_t *mutex);
int fiber_mutex_destroy(fiber_mutex_t *mutex);

/* Counting semaphore operations */
int fiber_sem_create(fiber_sem_t **sem, unsigned int initial_value);
int fiber_sem_wait(fiber_sem_t *sem);
int fiber_sem_post(fiber_sem_t *sem);
int fiber_sem_destroy(fiber_sem_t *sem);

/* Condition variable operations */
int fiber_cond_create(fiber_cond_t **cond);
int fiber_cond_wait(fiber_cond_t *cond, fiber_mutex_t *mutex);
int fiber_cond_signal(fiber_cond_t *cond);
int fiber_cond_broadcast(fiber_cond_t *cond);
int fiber_cond_destroy(fiber_cond_t *cond);

#endif
