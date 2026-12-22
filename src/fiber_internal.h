#ifndef FIBER_INTERNAL_H
#define FIBER_INTERNAL_H

#include "fiber.h"
#include <ucontext.h>
#include <stddef.h>
#include <stdint.h>

#define FIBER_STACK_SIZE (64 * 1024)

/* Internal Fiber Control Block */
struct fiber
{
    unsigned long id;

    ucontext_t context;

    void *stack;
    size_t stack_size;

    fiber_state_t state;

    fiber_func_t function;
    void *arg;

    struct fiber *next;
};

/* Fiber queue */
typedef struct
{
    fiber_t *head;
    fiber_t *tail;
    size_t count;
} fiber_queue_t;

/* Scheduler information */
extern ucontext_t scheduler_context;
extern fiber_t *current_fiber;

extern fiber_queue_t ready_queue;
extern fiber_queue_t blocked_queue;
extern fiber_queue_t finished_queue;

/* Internal scheduler state */
extern unsigned long next_fiber_id;
extern int scheduler_initialized;

/* Internal queue operations */
void queue_init(fiber_queue_t *queue);
void queue_push(fiber_queue_t *queue, fiber_t *fiber);
fiber_t *queue_pop(fiber_queue_t *queue);

#endif
