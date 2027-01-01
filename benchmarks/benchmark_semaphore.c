#define _GNU_SOURCE

#include "fiber.h"

#include <pthread.h>
#include <semaphore.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ITERATIONS 500000
#define TRIALS 5

static fiber_sem_t *fiber_a;
static fiber_sem_t *fiber_b;

static sem_t pthread_a;
static sem_t pthread_b;

static double elapsed_ns(struct timespec start, struct timespec end)
{
    return (double)(end.tv_sec - start.tv_sec) * 1000000000.0 +
           (double)(end.tv_nsec - start.tv_nsec);
}

static void fiber_task_a(void *arg)
{
    (void)arg;

    for (int i = 0; i < ITERATIONS; i++)
    {
        fiber_sem_wait(fiber_a);
        fiber_sem_post(fiber_b);
    }
}

static void fiber_task_b(void *arg)
{
    (void)arg;

    for (int i = 0; i < ITERATIONS; i++)
    {
        fiber_sem_wait(fiber_b);
        fiber_sem_post(fiber_a);
    }
}

static void *pthread_task_a(void *arg)
{
    (void)arg;

    for (int i = 0; i < ITERATIONS; i++)
    {
        while (sem_wait(&pthread_a) == -1)
        {
            if (errno != EINTR)
                exit(EXIT_FAILURE);
        }

        if (sem_post(&pthread_b) == -1)
            exit(EXIT_FAILURE);
    }

    return NULL;
}

static void *pthread_task_b(void *arg)
{
    (void)arg;

    for (int i = 0; i < ITERATIONS; i++)
    {
        while (sem_wait(&pthread_b) == -1)
        {
            if (errno != EINTR)
                exit(EXIT_FAILURE);
        }

        if (sem_post(&pthread_a) == -1)
            exit(EXIT_FAILURE);
    }

    return NULL;
}

static double benchmark_fiber(void)
{
    fiber_t *f1;
    fiber_t *f2;

    struct timespec start, end;

    /* Start timing before FiberCore initialization and setup. */
    clock_gettime(CLOCK_MONOTONIC, &start);

    if (fiber_init() != 0 ||
        fiber_sem_create(&fiber_a, 1) != 0 ||
        fiber_sem_create(&fiber_b, 0) != 0 ||
        fiber_create(&f1, fiber_task_a, NULL) != 0 ||
        fiber_create(&f2, fiber_task_b, NULL) != 0)
    {
        fprintf(stderr, "Fiber semaphore setup failed\n");
        exit(EXIT_FAILURE);
    }

    if (fiber_run() != 0)
    {
        fprintf(stderr, "Fiber semaphore execution failed\n");
        exit(EXIT_FAILURE);
    }

    if (fiber_sem_destroy(fiber_a) != 0 ||
        fiber_sem_destroy(fiber_b) != 0)
    {
        fprintf(stderr, "Fiber semaphore cleanup failed\n");
        exit(EXIT_FAILURE);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    return elapsed_ns(start, end);
}

static double benchmark_pthread(void)
{
    pthread_t t1, t2;

    struct timespec start, end;

    /* Start timing before POSIX semaphore initialization. */
    clock_gettime(CLOCK_MONOTONIC, &start);

    if (sem_init(&pthread_a, 0, 1) == -1 ||
        sem_init(&pthread_b, 0, 0) == -1)
    {
        perror("sem_init");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&t1, NULL, pthread_task_a, NULL) != 0 ||
        pthread_create(&t2, NULL, pthread_task_b, NULL) != 0)
    {
        fprintf(stderr, "pthread creation failed\n");
        exit(EXIT_FAILURE);
    }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    if (sem_destroy(&pthread_a) == -1 ||
        sem_destroy(&pthread_b) == -1)
    {
        perror("sem_destroy");
        exit(EXIT_FAILURE);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    return elapsed_ns(start, end);
}

int main(void)
{
    double fiber_total = 0.0;
    double pthread_total = 0.0;

    printf("\n======= Semaphore Ping-Pong Benchmark =======\n");
    printf("Iterations per participant: %d\n", ITERATIONS);
    printf("Trials: %d\n", TRIALS);
    printf("Optimization: -O2\n\n");

    for (int i = 0; i < TRIALS; i++)
    {
        double fiber_time = benchmark_fiber();
        double pthread_time = benchmark_pthread();

        fiber_total += fiber_time;
        pthread_total += pthread_time;

        printf("Trial %d:\n", i + 1);
        printf("  FiberCore: %.2f ms\n", fiber_time / 1000000.0);
        printf("  POSIX:     %.2f ms\n", pthread_time / 1000000.0);
    }

    printf("\n============= Average Results =============\n");

    printf("FiberCore: %.2f ms\n",
           fiber_total / TRIALS / 1000000.0);

    printf("POSIX:     %.2f ms\n",
           pthread_total / TRIALS / 1000000.0);

    printf("============================================\n");

    return EXIT_SUCCESS;
}
