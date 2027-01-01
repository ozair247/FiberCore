#define _GNU_SOURCE

#include "fiber.h"

#include <pthread.h>
#include <sched.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_YIELDS 1000000
#define THREADS 2
#define TRIALS 5

static unsigned long fiber_yields;
static atomic_ulong pthread_yields;

static double elapsed_ns(struct timespec start, struct timespec end)
{
    return (double)(end.tv_sec - start.tv_sec) * 1000000000.0 +
           (double)(end.tv_nsec - start.tv_nsec);
}

static void fiber_task(void *arg)
{
    (void)arg;

    while (fiber_yields < TOTAL_YIELDS)
    {
        fiber_yields++;
        fiber_yield();
    }
}

static void *pthread_task(void *arg)
{
    (void)arg;

    for (unsigned long i = 0; i < TOTAL_YIELDS / THREADS; i++)
    {
        atomic_fetch_add(&pthread_yields, 1);
        sched_yield();
    }

    return NULL;
}

static double benchmark_fiber(void)
{
    fiber_t *f1;
    fiber_t *f2;

    struct timespec start, end;

    fiber_yields = 0;

    /* Start timing before FiberCore initialization and creation. */
    clock_gettime(CLOCK_MONOTONIC, &start);

    if (fiber_init() != 0 ||
        fiber_create(&f1, fiber_task, NULL) != 0 ||
        fiber_create(&f2, fiber_task, NULL) != 0)
    {
        fprintf(stderr, "Fiber setup failed\n");
        exit(EXIT_FAILURE);
    }

    if (fiber_run() != 0)
    {
        fprintf(stderr, "Fiber execution failed\n");
        exit(EXIT_FAILURE);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    if (fiber_yields != TOTAL_YIELDS)
    {
        fprintf(stderr, "Incorrect fiber yield count: %lu\n", fiber_yields);
        exit(EXIT_FAILURE);
    }

    return elapsed_ns(start, end);
}

static double benchmark_pthread(void)
{
    pthread_t threads[THREADS];

    struct timespec start, end;

    atomic_store(&pthread_yields, 0);

    /* Start timing before pthread creation. */
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < THREADS; i++)
    {
        if (pthread_create(&threads[i], NULL, pthread_task, NULL) != 0)
        {
            fprintf(stderr, "pthread creation failed\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    if (atomic_load(&pthread_yields) != TOTAL_YIELDS)
    {
        fprintf(stderr, "Incorrect pthread yield count\n");
        exit(EXIT_FAILURE);
    }

    return elapsed_ns(start, end);
}

int main(void)
{
    double fiber_total = 0.0;
    double pthread_total = 0.0;

    printf("\n========== Yield Benchmark ==========\n");
    printf("Total yields per implementation: %d\n", TOTAL_YIELDS);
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
        printf("  pthread:   %.2f ms\n", pthread_time / 1000000.0);
    }

    printf("\n========== Average Results ==========\n");

    printf("FiberCore: %.2f ms\n",
           fiber_total / TRIALS / 1000000.0);

    printf("pthread:   %.2f ms\n",
           pthread_total / TRIALS / 1000000.0);

    printf("FiberCore average per yield: %.2f ns\n",
           fiber_total / TRIALS / TOTAL_YIELDS);

    printf("pthread average per yield:   %.2f ns\n",
           pthread_total / TRIALS / TOTAL_YIELDS);

    printf("=====================================\n");

    return EXIT_SUCCESS;
}
