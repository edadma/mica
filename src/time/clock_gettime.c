/* clock_gettime: the clock's reading (POSIX.1-2024 clock_gettime, docs/libc.md § Clocks and
   sleeping). Answers 0, or -1 with errno EINVAL for a clock id none of CLOCK_REALTIME,
   CLOCK_MONOTONIC and CLOCK_PROCESS_CPUTIME_ID, or one the target cannot read, *tp then untouched. */
#include <errno.h>
#include "__time.h"

int clock_gettime(clockid_t clock_id, struct timespec *tp)
{
    int e = __yalibc_clock(clock_id, tp);

    if (e) {
        errno = e;
        return -1;
    }
    return 0;
}
