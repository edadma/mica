/* pthread_cleanup_pop's function: removes the innermost cleanup handler from the thread's stack and,
   execute not being 0, calls it with its argument (POSIX.1-2024). The handler is off the stack
   before it runs. */
#include "__pthread.h"

void __yalibc_pthread_cleanup_pop(int execute)
{
    struct __yalibc_pthread_cleanup *handler = __yalibc_pthread_cleanups;

    __yalibc_pthread_cleanups = handler->__next;
    if (execute)
        handler->__routine(handler->__arg);
}
