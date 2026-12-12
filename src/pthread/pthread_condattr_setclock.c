/* pthread_condattr_setclock: sets the clock *attr's condition variables time their waits by to
   clock_id, CLOCK_REALTIME or CLOCK_MONOTONIC, and answers 0 (POSIX.1-2024); EINVAL, nothing set,
   for any other, a processor-time clock among them. */
#include <errno.h>
#include <pthread.h>

int pthread_condattr_setclock(pthread_condattr_t *attr, clockid_t clock_id)
{
    if (clock_id != CLOCK_REALTIME && clock_id != CLOCK_MONOTONIC)
        return EINVAL;
    attr->__clock = clock_id;
    return 0;
}
