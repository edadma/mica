/* pthread_self: the calling thread's id (POSIX.1-2024): the one thread's, 1. */
#include "__pthread.h"

pthread_t pthread_self(void)
{
    return __YALIBC_THREAD;
}
