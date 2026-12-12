/* __yalibc_pthread_wait: the wait of a timed lock that no other thread can release, there being
   none. Waits until clock_id reads *abstime, through __yalibc_wait_until, and answers ETIMEDOUT; a
   time before the Epoch has passed and is not waited for. A clock that is neither CLOCK_REALTIME nor
   CLOCK_MONOTONIC, a tv_nsec outside [0, 1e9) or a clock the target cannot read answers EINVAL after
   no wait. */
#include <errno.h>
#include "__pthread.h"
#include "__time.h"

int __yalibc_pthread_wait(clockid_t clock_id, const struct timespec *abstime)
{
    if (clock_id != CLOCK_REALTIME && clock_id != CLOCK_MONOTONIC)
        return EINVAL;
    if (abstime->tv_nsec < 0 || abstime->tv_nsec >= 1000000000L)
        return EINVAL;
    if (abstime->tv_sec >= 0 && __yalibc_wait_until(clock_id, abstime) != 0)
        return EINVAL;
    return ETIMEDOUT;
}
