// clock_settime is EPERM for a clock that could be set and EINVAL for CLOCK_MONOTONIC, a clock id
// that is none and a tv_nsec outside [0, 1e9); clock_getcpuclockid answers the process's clock for
// its own id and for 0, and ESRCH, its clock id untouched and errno unset, for any other;
// CLOCK_THREAD_CPUTIME_ID is named and no clock. (The timers are the ptimer_ programs'.)
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
int main(void) {
    struct timespec t;
    struct itimerspec its;
    clockid_t c = 77;
    int r;

    t.tv_sec = 5; t.tv_nsec = 0;
    E(clock_settime(CLOCK_REALTIME, &t)); E(clock_settime(CLOCK_PROCESS_CPUTIME_ID, &t));
    E(clock_settime(CLOCK_MONOTONIC, &t)); E(clock_settime(CLOCK_THREAD_CPUTIME_ID, &t)); E(clock_settime(-1, &t)); eol();
    t.tv_nsec = 1000000000L; E(clock_settime(CLOCK_REALTIME, &t));
    t.tv_nsec = -1; E(clock_settime(CLOCK_REALTIME, &t));
    t.tv_nsec = 999999999L; E(clock_settime(CLOCK_REALTIME, &t)); eol();

    E(clock_getcpuclockid(0, &c)); pd(c); c = 77;
    E(clock_getcpuclockid(getpid(), &c)); pd(c); c = 77;
    E(clock_getcpuclockid(getpid() + 1, &c)); pd(c);
    E(clock_getcpuclockid(-1, &c)); pd(c); eol();
    E(clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t)); E(clock_getres(CLOCK_THREAD_CPUTIME_ID, &t)); eol();
    pd(sizeof its == 2 * sizeof t); pd(CLOCK_THREAD_CPUTIME_ID != CLOCK_PROCESS_CPUTIME_ID); eol();
    return 0;
}
