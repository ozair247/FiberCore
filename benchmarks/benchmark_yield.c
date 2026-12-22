#define _POSIX_C_SOURCE 200809L

#include "fiber.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_YIELDS 1000000

static int completed_yields = 0;

static void benchmark_task(void *arg)
{
    (void)arg;

    while (completed_yields < TOTAL_YIELDS)
    {
        completed_yields++;

        fiber_yield();
    }
}

static double elapsed_nanoseconds(struct timespec start,
                                  struct timespec end)
{
    double seconds = (double)(end.tv_sec - start.tv_sec);
    double nanoseconds = (double)(end.tv_nsec - start.tv_nsec);

    return seconds * 1000000000.0 + nanoseconds;
}

int main(void)
{
    fiber_t *fiber1;
    fiber_t *fiber2;

    struct timespec start;
    struct timespec end;

    if (fiber_init() != 0)
        return EXIT_FAILURE;

    if (fiber_create(&fiber1, benchmark_task, NULL) != 0 ||
        fiber_create(&fiber2, benchmark_task, NULL) != 0)
    {
        return EXIT_FAILURE;
    }

    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0)
        return EXIT_FAILURE;

    if (fiber_run() != 0)
        return EXIT_FAILURE;

    if (clock_gettime(CLOCK_MONOTONIC, &end) != 0)
        return EXIT_FAILURE;

    double total_ns = elapsed_nanoseconds(start, end);
    double average_ns = total_ns / completed_yields;

    printf("\n========== FiberCore Benchmark ==========\n");
    printf("Total yields:       %d\n", completed_yields);
    printf("Total time:         %.2f ms\n", total_ns / 1000000.0);
    printf("Average per yield:  %.2f ns\n", average_ns);
    printf("=========================================\n");

    return EXIT_SUCCESS;
}
