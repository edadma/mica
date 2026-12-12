// time.h's clock ids, flags and timespec (POSIX.1-2024 time.h); clock_gettime reads CLOCK_REALTIME as
// the calendar time in whole seconds (the port's clock fixed at the .time), CLOCK_MONOTONIC and
// CLOCK_PROCESS_CPUTIME_ID as the cycles since reset, a valid timespec; any other id is -1 with EINVAL
// and the timespec untouched. clock_getres: 1 s for the calendar clock, one cycle rounded up, 3334 ns,
// for the other two, NULL allowed; timespec_get answers TIME_UTC and the calendar time, 0 for any
// other base, the timespec untouched; errno untouched where they succeed.
#include <errno.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "clock_prelude.h"
int main(void) {
    static const int bad[] = { 3, -1, 99, 255, 256 };
    struct timespec t, r;
    int i;
    pd(CLOCK_REALTIME); pd(CLOCK_MONOTONIC); pd(CLOCK_PROCESS_CPUTIME_ID); pd(TIMER_ABSTIME); pd(TIME_UTC);
    pd(sizeof t.tv_sec); pd(sizeof t.tv_nsec); pd(sizeof(clockid_t) == sizeof(int)); eol();
    errno = 0;
    pd(clock_gettime(CLOCK_REALTIME, &t)); pts(&t); eol();
    for (i = CLOCK_MONOTONIC; i <= CLOCK_PROCESS_CPUTIME_ID; i++) {
        t = ts(-5, -6);
        pd(clock_gettime(i, &t)); pd(t.tv_sec >= 0); pd(t.tv_nsec >= 0 && t.tv_nsec < 1000000000L); pd(t.tv_sec > 0 || t.tv_nsec > 0); eol();
    }
    pd(errno); eol();
    for (i = 0; i < 5; i++) { t = ts(5, 6); errno = 0; pd(clock_gettime(bad[i], &t)); pd(errno == EINVAL); pts(&t); eol(); }
    errno = 0;
    for (i = CLOCK_REALTIME; i <= CLOCK_PROCESS_CPUTIME_ID; i++) { r = ts(9, 9); pd(clock_getres(i, &r)); pts(&r); eol(); }
    pd(clock_getres(CLOCK_REALTIME, NULL)); pd(clock_getres(CLOCK_MONOTONIC, NULL)); pd(clock_getres(CLOCK_PROCESS_CPUTIME_ID, NULL)); pd(errno); eol();
    for (i = 0; i < 5; i++) { r = ts(9, 9); errno = 0; pd(clock_getres(bad[i], &r)); pd(errno == EINVAL); pts(&r); eol(); }
    errno = 0; pd(clock_getres(3, NULL)); pd(errno == EINVAL); eol();
    errno = 0; t = ts(5, 6); pd(timespec_get(&t, TIME_UTC)); pts(&t); pd(errno); eol();
    t = ts(5, 6); pd(timespec_get(&t, 0)); pts(&t); eol();
    t = ts(5, 6); pd(timespec_get(&t, 2)); pts(&t); eol();
    t = ts(5, 6); pd(timespec_get(&t, -1)); pts(&t); eol();
    return 0;
}
