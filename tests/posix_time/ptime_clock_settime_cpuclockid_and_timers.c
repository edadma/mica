// clock_settime is EPERM for a clock that could be set and EINVAL for CLOCK_MONOTONIC, a clock id
// that is none and a tv_nsec outside [0, 1e9); clock_getcpuclockid answers the process's clock for
// its own id and for 0, and ESRCH, its clock id untouched and errno unset, for any other;
// CLOCK_THREAD_CPUTIME_ID is named and no clock; timer_create is EAGAIN on each clock and EINVAL on
// none, its id untouched; every other timer call is EINVAL, no id being a timer's.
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
    struct sigevent ev;
    clockid_t c = 77;
    timer_t id = 55;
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

    memset(&ev, 0, sizeof ev); ev.sigev_notify = SIGEV_NONE;
    E(timer_create(CLOCK_REALTIME, &ev, &id)); E(timer_create(CLOCK_MONOTONIC, NULL, &id));
    E(timer_create(CLOCK_PROCESS_CPUTIME_ID, NULL, &id)); E(timer_create(CLOCK_THREAD_CPUTIME_ID, NULL, &id));
    E(timer_create(-1, NULL, &id)); pd(id); eol();
    memset(&its, 0, sizeof its);
    E(timer_delete(0)); E(timer_getoverrun(0)); E(timer_gettime(0, &its)); E(timer_settime(0, TIMER_ABSTIME, &its, &its));
    E(timer_delete(id)); eol();
    pd(sizeof its == 2 * sizeof t); pd(CLOCK_THREAD_CPUTIME_ID != CLOCK_PROCESS_CPUTIME_ID); eol();
    return 0;
}
