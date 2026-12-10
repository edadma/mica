// clock_nanosleep over the emulator's clocks, the calendar time fixed at the .time: it answers an
// error number and leaves errno alone. On CLOCK_MONOTONIC, with TIMER_ABSTIME, a time passed returns
// at once and a time ahead is waited for, the clock reading it or later after; on CLOCK_REALTIME, in
// whole seconds, a deadline 2 s ahead is waited for, and an interval of 1 s ends with time()
// another second on; any other bit of flags beside TIMER_ABSTIME is ignored. EINVAL for an unknown
// clock id and for tv_nsec -1 or 1000000000 or a negative tv_sec, absolute or not; ENOTSUP for
// CLOCK_PROCESS_CPUTIME_ID. sleep(1) waits at least the second, by CLOCK_MONOTONIC, and answers 0,
// overshooting less than 4 readings back to back, as nanosleep does; sleep(0) answers 0.
#include <errno.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "clock_prelude.h"
int main(void) {
    static const long long bs[] = { 0, 0, -1, -1 };
    static const long bn[] = { -1, 1000000000L, 0, 999999999L };
    struct timespec a, b, d;
    long long g, e;
    int i;
    clock_gettime(CLOCK_MONOTONIC, &a); clock_gettime(CLOCK_MONOTONIC, &b); g = el(&a, &b);
    errno = 0;
    d = ts(1, 0);
    pd(clock_nanosleep(CLOCK_PROCESS_CPUTIME_ID, 0, &d, NULL)); pd(clock_nanosleep(CLOCK_PROCESS_CPUTIME_ID, TIMER_ABSTIME, &d, NULL));
    pd(clock_nanosleep(3, 0, &d, NULL)); pd(clock_nanosleep(-1, TIMER_ABSTIME, &d, NULL)); pd(errno); eol();
    for (i = 0; i < 4; i++) {
        d = ts(bs[i], bn[i]);
        pd(clock_nanosleep(CLOCK_MONOTONIC, 0, &d, NULL)); pd(clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &d, NULL));
        pd(clock_nanosleep(CLOCK_REALTIME, 0, &d, NULL)); pd(clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, &d, NULL)); eol();
    }
    d = ts(0, 0);
    clock_gettime(CLOCK_MONOTONIC, &a); pd(clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &d, NULL)); clock_gettime(CLOCK_MONOTONIC, &b);
    pd(el(&a, &b) < 4 * g); eol();
    clock_gettime(CLOCK_MONOTONIC, &d); d.tv_nsec += 5000000L; if (d.tv_nsec >= 1000000000L) { d.tv_nsec -= 1000000000L; d.tv_sec++; }
    pd(clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME | 0x10, &d, NULL)); clock_gettime(CLOCK_MONOTONIC, &b); pd(later(&d, &b)); eol();
    d = ts(1699999999, 0);
    clock_gettime(CLOCK_MONOTONIC, &a); pd(clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, &d, NULL)); clock_gettime(CLOCK_MONOTONIC, &b);
    pd(el(&a, &b) < 4 * g); eol();
    d = ts(1700000002, 0);
    pd(clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, &d, NULL)); pll(time(NULL)); eol();
    d = ts(1, 0);
    pd(clock_nanosleep(CLOCK_REALTIME, 0, &d, NULL)); pll(time(NULL)); pd(errno); eol();
    clock_gettime(CLOCK_MONOTONIC, &a); pu(sleep(1)); clock_gettime(CLOCK_MONOTONIC, &b);
    e = el(&a, &b); pd(e >= 1000000000LL); pd(e - 1000000000LL < 4 * g); eol();
    clock_gettime(CLOCK_MONOTONIC, &a); pu(sleep(0)); clock_gettime(CLOCK_MONOTONIC, &b);
    pd(el(&a, &b) < 4 * g); pd(errno); eol();
    return 0;
}
