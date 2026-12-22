#include "fiber_internal.h"

int main(void)
{
    fiber_t *fiber = NULL;

    fiber_queue_t queue;

    queue_init(&queue);

    if (queue.count != 0)
    {
        return 1;
    }

    (void)fiber;

    return 0;
}
