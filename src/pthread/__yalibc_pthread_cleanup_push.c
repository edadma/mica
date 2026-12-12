/* pthread_cleanup_push's function: pushes routine and its argument arg onto the thread's stack of
   cleanup handlers (POSIX.1-2024), in *handler, an object of the block the macro opens. The stack is
   __yalibc_pthread_cleanups, innermost first. */
#include "__pthread.h"

struct __yalibc_pthread_cleanup *__yalibc_pthread_cleanups;

void __yalibc_pthread_cleanup_push(struct __yalibc_pthread_cleanup *handler, void (*routine)(void *), void *arg)
{
    handler->__routine = routine;
    handler->__arg = arg;
    handler->__next = __yalibc_pthread_cleanups;
    __yalibc_pthread_cleanups = handler;
}
