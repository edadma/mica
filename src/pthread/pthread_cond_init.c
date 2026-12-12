/* pthread_cond_init: makes *cond a condition variable with *attr's attributes, or the default ones
   for a null attr, and answers 0 (POSIX.1-2024). All it keeps is the clock its timed waits read,
   CLOCK_REALTIME by default. */
#include <pthread.h>

int pthread_cond_init(pthread_cond_t *restrict cond, const pthread_condattr_t *restrict attr)
{
    cond->__clock = attr ? attr->__clock : CLOCK_REALTIME;
    return 0;
}
