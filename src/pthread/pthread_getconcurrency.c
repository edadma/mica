/* pthread_getconcurrency: the concurrency level pthread_setconcurrency last set, or 0 if it has set
   none (POSIX.1-2008; POSIX.1-2024 has removed the two functions). */
#include "__pthread.h"

int pthread_getconcurrency(void)
{
    return __yalibc_pthread_concurrency;
}
