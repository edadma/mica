/* clock_getres: what one step of a clock is (POSIX.1-2024 clock_getres, docs/libc.md § Clocks and
   sleeping), stored in *res unless res is NULL: CLOCK_REALTIME's 1 second, the stub counting whole
   seconds; CLOCK_MONOTONIC's and CLOCK_PROCESS_CPUTIME_ID's one cycle, 1e9 / __YALIBC_CYCLES_PER_SECOND
   nanoseconds rounded up, no finer than the clock is (3334 on Bitty8, where a cycle is 3333 1/3).
   Answers 0, or -1 with errno EINVAL, as clock_gettime does, for a clock id none of the three or a
   clock the target cannot read, which it reads once to know. */
#include "__port.h"
#include <errno.h>
#include "__time.h"

int clock_getres(clockid_t clock_id, struct timespec *res)
{
    struct timespec t;

    if (__yalibc_clock(clock_id, &t)) {
        errno = EINVAL;
        return -1;
    }
    if (res) {
        if (clock_id == CLOCK_REALTIME) {
            res->tv_sec = 1;
            res->tv_nsec = 0;
        } else {
            res->tv_sec = 0;
            res->tv_nsec = (long)((1000000000ULL + __YALIBC_CYCLES_PER_SECOND - 1) / __YALIBC_CYCLES_PER_SECOND);
        }
    }
    return 0;
}
