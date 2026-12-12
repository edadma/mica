/* pthread_condattr_getclock: stores in *clock_id the clock *attr's condition variables time their
   waits by, and answers 0 (POSIX.1-2024). */
#include <pthread.h>

int pthread_condattr_getclock(const pthread_condattr_t *restrict attr, clockid_t *restrict clock_id)
{
    *clock_id = attr->__clock;
    return 0;
}
