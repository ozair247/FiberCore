#ifndef FIBER_INTERNAL_H
#define FIBER_INTERNAL_H

#include "fiber.h"
#include <ucontext.h>
#include <stddef.h>
#include <stdint.h>
#include <signal.h>

#define FIBER_STACK_SIZE (64 * 1024)

#define FIBER_TIMER_INTERVAL_US 10000

struct fiber
{
    unsigned long id;
    ucontext_t context;

    void *stack;
    size_t stack_size;

    fiber_state_t state;
    fiber_priority_t priority;
    int effective_priority;
    unsigned long waiting_time;

    fiber_func_t function;
    void *arg;

    struct fiber *next;
    struct fiber *wait_next;
};

typedef struct
{
    fiber_t *head;
    fiber_t *tail;
    size_t count;
} fiber_queue_t;

typedef struct
{
    fiber_t *head;
    fiber_t *tail;
    size_t count;
} fiber_wait_queue_t;

extern ucontext_t scheduler_context;
extern fiber_t *current_fiber;

extern fiber_queue_t ready_queue;
extern fiber_queue_t blocked_queue;
extern fiber_queue_t finished_queue;

extern unsigned long next_fiber_id;
extern int scheduler_initialized;
extern size_t blocked_count;

int fiber_signal_block(sigset_t *old_mask);
int fiber_signal_restore(const sigset_t *old_mask);

void queue_init(fiber_queue_t *queue);
void queue_push(fiber_queue_t *queue, fiber_t *fiber);
fiber_t *queue_pop(fiber_queue_t *queue);

void fiber_wait_queue_init(fiber_wait_queue_t *queue);
void fiber_wait_queue_push(fiber_wait_queue_t *queue, fiber_t *fiber);
fiber_t *fiber_wait_queue_pop(fiber_wait_queue_t *queue);

int fiber_block_current(fiber_wait_queue_t *queue);
fiber_t *fiber_wake_one(fiber_wait_queue_t *queue);
void fiber_wake_all(fiber_wait_queue_t *queue);

#endif
