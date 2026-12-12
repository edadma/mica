// timer_create makes a timer on CLOCK_REALTIME, CLOCK_MONOTONIC and CLOCK_PROCESS_CPUTIME_ID, with a
// null sigevent or SIGEV_SIGNAL or SIGEV_NONE, each with an id of its own; it is EINVAL for
// CLOCK_THREAD_CPUTIME_ID and a clock id that is none, a sigev_notify none of the three and a
// SIGEV_SIGNAL sigev_signo that is no signal (a SIGEV_NONE one is not looked at), and EAGAIN for
// SIGEV_THREAD and once TIMER_MAX timers exist, its id untouched each time. A deleted timer's place
// is made again. Every timer call is EINVAL for an id no timer has: 0, -1, one past TIMER_MAX, a
// deleted one. sysconf answers TIMER_MAX, at least _POSIX_TIMER_MAX.
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <time.h>
#include <limits.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
int main(void) {
    struct sigevent ev;
    struct itimerspec its;
    timer_t a = 55, b = 55, c = 55, id = 55, all[TIMER_MAX];
    int r, i, n;

    E(timer_create(CLOCK_REALTIME, NULL, &a)); E(timer_create(CLOCK_MONOTONIC, NULL, &b));
    E(timer_create(CLOCK_PROCESS_CPUTIME_ID, NULL, &c));
    pd(a != b && b != c && a != c); pd(a != 55 && b != 55 && c != 55); eol();

    E(timer_create(CLOCK_THREAD_CPUTIME_ID, NULL, &id)); E(timer_create(-1, NULL, &id));
    E(timer_create(77, NULL, &id)); pd(id); eol();

    memset(&ev, 0, sizeof ev);
    ev.sigev_notify = SIGEV_THREAD; ev.sigev_signo = SIGUSR1; E(timer_create(CLOCK_MONOTONIC, &ev, &id));
    ev.sigev_notify = 99; E(timer_create(CLOCK_MONOTONIC, &ev, &id));
    ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = 0; E(timer_create(CLOCK_MONOTONIC, &ev, &id));
    ev.sigev_signo = 16; E(timer_create(CLOCK_MONOTONIC, &ev, &id));
    ev.sigev_signo = 40; E(timer_create(CLOCK_MONOTONIC, &ev, &id));
    ev.sigev_signo = -1; E(timer_create(CLOCK_MONOTONIC, &ev, &id)); pd(id); eol();
    ev.sigev_signo = SIGRTMAX; E(timer_create(CLOCK_MONOTONIC, &ev, &id)); pd(id != 55); E(timer_delete(id));
    ev.sigev_notify = SIGEV_NONE; ev.sigev_signo = 0; E(timer_create(CLOCK_MONOTONIC, &ev, &id)); E(timer_delete(id)); eol();

    E(timer_delete(a)); E(timer_delete(b)); E(timer_delete(c)); eol();
    for (n = 0; n < TIMER_MAX && timer_create(CLOCK_MONOTONIC, NULL, &all[n]) == 0; n++)
        ;
    pd(n == TIMER_MAX); id = 55; E(timer_create(CLOCK_REALTIME, NULL, &id)); pd(id);
    E(timer_delete(all[7])); E(timer_create(CLOCK_REALTIME, NULL, &id)); pd(id == all[7]); eol();
    for (i = 0; i < n; i++)
        if (timer_delete(all[i]) != 0)
            ps("delete failed ");
    eol();

    memset(&its, 0, sizeof its);
    E(timer_delete(all[0])); E(timer_delete(0)); E(timer_delete(-1)); E(timer_delete(TIMER_MAX + 1)); eol();
    E(timer_gettime(all[0], &its)); E(timer_getoverrun(all[0])); E(timer_settime(all[0], 0, &its, NULL));
    E(timer_gettime(0, &its)); E(timer_getoverrun(-1)); E(timer_settime(TIMER_MAX + 1, 0, &its, &its)); eol();

    pd(sysconf(_SC_TIMER_MAX) == TIMER_MAX); pd(TIMER_MAX >= _POSIX_TIMER_MAX); eol();
    return 0;
}
