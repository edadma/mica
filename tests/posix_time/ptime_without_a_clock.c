// A target with no clock: its _clock and _time answer all ones with errno ENOSYS, as Bitty8's none
// host's do (docs/abi.md § The none host), here a program's own. Every clock is then one the target
// cannot read: clock_gettime and clock_getres -1 with errno EINVAL, the timespec untouched;
// timespec_get 0, untouched; nanosleep -1 with EINVAL, *rmtp untouched; clock_nanosleep EINVAL on
// either clock, relative or absolute, errno as the stub left it; sleep answers its whole count
// unslept; time and clock -1.
#include <errno.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "clock_prelude.h"
unsigned long long _clock(void) { errno = ENOSYS; return ~0ULL; }
long long _time(void) { errno = ENOSYS; return -1; }
int main(void) {
    struct timespec t, rem;
    int i;
    for (i = CLOCK_REALTIME; i <= CLOCK_PROCESS_CPUTIME_ID; i++) {
        t = ts(5, 6); errno = 0; pd(clock_gettime(i, &t)); pd(errno == EINVAL); pts(&t);
        t = ts(5, 6); errno = 0; pd(clock_getres(i, &t)); pd(errno == EINVAL); pts(&t);
        errno = 0; pd(clock_getres(i, NULL)); pd(errno == EINVAL); eol();
    }
    t = ts(5, 6); pd(timespec_get(&t, TIME_UTC)); pts(&t); eol();
    t = ts(0, 1); rem = ts(77, 77); errno = 0; pd(nanosleep(&t, &rem)); pd(errno == EINVAL); pts(&rem); eol();
    for (i = CLOCK_REALTIME; i <= CLOCK_MONOTONIC; i++) {
        errno = 0; pd(clock_nanosleep(i, 0, &t, NULL)); pd(errno == ENOSYS);
        errno = 0; pd(clock_nanosleep(i, TIMER_ABSTIME, &t, NULL)); pd(errno == ENOSYS); eol();
    }
    pu(sleep(5)); pu(sleep(0)); pll(time(NULL)); pd(clock() == (clock_t)-1); eol();
    return 0;
}
