/* thrd_current: the calling thread's identifier (C11 §7.26.5.2), the one thread's, 1. */
#include <threads.h>

thrd_t thrd_current(void)
{
    return 1;
}
