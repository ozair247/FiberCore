#include "fiber_internal.h"
#include <stdio.h>

int main(void)
{
    if (fiber_init() != 0)
    {
        printf("FAIL: fiber_init()\n");
        return 1;
    }

    if (ready_queue.count != 0 ||
        blocked_queue.count != 0 ||
        finished_queue.count != 0)
    {
        printf("FAIL: Queues were not initialized\n");
        return 1;
    }

    if (current_fiber != NULL)
    {
        printf("FAIL: Current fiber should be NULL\n");
        return 1;
    }

    /* Test repeated initialization */
    if (fiber_init() != 0)
    {
        printf("FAIL: Repeated initialization\n");
        return 1;
    }

    printf("PASS: fiber_init() tests completed successfully!\n");

    return 0;
}
