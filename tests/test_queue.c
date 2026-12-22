#include "fiber_internal.h"
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    fiber_queue_t queue;

    fiber_t first;
    fiber_t second;
    fiber_t third;

    queue_init(&queue);

    if (queue.count != 0 || queue.head != NULL || queue.tail != NULL)
    {
        printf("FAIL: Queue initialization\n");
        return 1;
    }

    queue_push(&queue, &first);
    queue_push(&queue, &second);
    queue_push(&queue, &third);

    if (queue.count != 3)
    {
        printf("FAIL: Queue insertion\n");
        return 1;
    }

    if (queue_pop(&queue) != &first)
    {
        printf("FAIL: FIFO order (first)\n");
        return 1;
    }

    if (queue_pop(&queue) != &second)
    {
        printf("FAIL: FIFO order (second)\n");
        return 1;
    }

    if (queue_pop(&queue) != &third)
    {
        printf("FAIL: FIFO order (third)\n");
        return 1;
    }

    if (queue.count != 0 || queue.head != NULL || queue.tail != NULL)
    {
        printf("FAIL: Queue empty state\n");
        return 1;
    }

    if (queue_pop(&queue) != NULL)
    {
        printf("FAIL: Empty queue handling\n");
        return 1;
    }

    printf("PASS: All queue tests completed successfully!\n");

    return 0;
}
