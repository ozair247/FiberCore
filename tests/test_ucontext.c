#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>

#define STACK_SIZE 65536

ucontext_t main_context;
ucontext_t fiber_context;

void fiber_function()
{
    printf("Fiber: Hello from the user-level fiber!\n");
    printf("Fiber: Executing on its own stack.\n");
}

int main()
{
    char *stack;

    stack = malloc(STACK_SIZE);

    if (stack == NULL)
    {
        printf("Error: Stack allocation failed.\n");
        return 1;
    }

    if (getcontext(&fiber_context) == -1)
    {
        perror("getcontext");
        free(stack);
        return 1;
    }

    fiber_context.uc_stack.ss_sp = stack;
    fiber_context.uc_stack.ss_size = STACK_SIZE;
    fiber_context.uc_stack.ss_flags = 0;

    fiber_context.uc_link = &main_context;

    makecontext(&fiber_context, fiber_function, 0);

    printf("Main: Switching to fiber...\n");

    if (swapcontext(&main_context, &fiber_context) == -1)
    {
        perror("swapcontext");
        free(stack);
        return 1;
    }

    printf("Main: Fiber finished successfully!\n");

    free(stack);

    return 0;
}

