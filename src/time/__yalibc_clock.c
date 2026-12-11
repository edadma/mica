/* __yalibc_clock: a clock's reading, what clock_gettime answers and clock_nanosleep starts a relative
   wait from (docs/libc.md § Clocks and sleeping). CLOCK_REALTIME is the target's _time, whole seconds,
   tv_nsec 0; CLOCK_MONOTONIC and CLOCK_PROCESS_CPUTIME_ID are its _clock's cycles since reset over
   __YALIBC_CYCLES_PER_SECOND, rounded down to the nanosecond. A stub answering -1 (all ones) has no such
   clock: EINVAL, the answer POSIX gives for a clock that is not known.

   The nanoseconds are exact for any 64-bit count c at a rate r: c = q r + m with m < r, so c 1e9 / r
   is q 1e9 + m 1e9 / r, the seconds q = c / r and the nanoseconds m 1e9 / r rounded down, below 1e9
   since m < r. m 1e9 < r 1e9 fits an unsigned long long while r is at most 18,446,744,073 (2^64 / 1e9),
   which the check below holds the port's rate to, with 2 at least, so that clock_getres's one cycle is
   less than a second. */
#include "__port.h"
#include <errno.h>
#include "__time.h"

typedef char __yalibc_rate_fits[__YALIBC_CYCLES_PER_SECOND >= 2 && __YALIBC_CYCLES_PER_SECOND <= 18446744073ULL ? 1 : -1];

int __yalibc_clock(clockid_t clock_id, struct timespec *tp)
{
    if (clock_id == CLOCK_REALTIME) {
        time_t t = _time();

        if (t == -1)
            return EINVAL;
        tp->tv_sec = t;
        tp->tv_nsec = 0;
        return 0;
    }
    if (clock_id == CLOCK_MONOTONIC || clock_id == CLOCK_PROCESS_CPUTIME_ID) {
        unsigned long long c = _clock(), q;

        if (c == ~0ULL)
            return EINVAL;
        q = c / __YALIBC_CYCLES_PER_SECOND;
        tp->tv_sec = (time_t)q;
        tp->tv_nsec = (long)((c - q * __YALIBC_CYCLES_PER_SECOND) * 1000000000U / __YALIBC_CYCLES_PER_SECOND);
        return 0;
    }
    return EINVAL;
}
