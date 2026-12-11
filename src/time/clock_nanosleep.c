/* clock_nanosleep: waits on clock_id, CLOCK_REALTIME or CLOCK_MONOTONIC, until it reads *rqtp with
   TIMER_ABSTIME in flags, else for the interval *rqtp from its reading now (POSIX.1-2024
   clock_nanosleep, docs/libc.md § Clocks and sleeping). The wait is __yalibc_wait_until's, a port hook;
   a time already passed returns at once. Answers 0, or the error number: EINVAL for tv_nsec outside
   [0, 1e9), a negative tv_sec, a clock id time.h does not name or a clock the target cannot read;
   ENOTSUP for CLOCK_PROCESS_CPUTIME_ID, which a port's own wait may not advance. Nothing interrupts
   the wait (no signal is delivered while it runs), so *rmtp, which only an interruption writes, is
   never written. An interval ending past the largest time_t ends there. Bits of flags other than
   TIMER_ABSTIME are ignored. */
#include <errno.h>
#include "__time.h"

int clock_nanosleep(clockid_t clock_id, int flags, const struct timespec *rqtp, struct timespec *rmtp)
{
    struct timespec t;
    int carry, e;

    (void)rmtp;
    if (clock_id == CLOCK_PROCESS_CPUTIME_ID)
        return ENOTSUP;
    if (clock_id != CLOCK_REALTIME && clock_id != CLOCK_MONOTONIC)
        return EINVAL;
    if (rqtp->tv_nsec < 0 || rqtp->tv_nsec >= 1000000000L || rqtp->tv_sec < 0)
        return EINVAL;
    if (flags & TIMER_ABSTIME)
        return __yalibc_wait_until(clock_id, rqtp);
    e = __yalibc_clock(clock_id, &t);
    if (e)
        return e;
    t.tv_nsec += rqtp->tv_nsec;
    carry = t.tv_nsec >= 1000000000L;
    if (carry)
        t.tv_nsec -= 1000000000L;
    if (t.tv_sec > (time_t)(~0ULL >> 1) - rqtp->tv_sec - carry) {
        t.tv_sec = (time_t)(~0ULL >> 1);
        t.tv_nsec = 999999999L;
    } else
        t.tv_sec += rqtp->tv_sec + carry;
    return __yalibc_wait_until(clock_id, &t);
}
