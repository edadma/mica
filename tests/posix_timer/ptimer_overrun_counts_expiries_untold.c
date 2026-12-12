// A periodic timer whose expiries pass while no wait tells them tells them with one signal, and
// timer_getoverrun answers the rest: in the handler of a signal delivered at once, and after
// sigwaitinfo takes a blocked one. While its signal stays pending the timer sends no other and each
// expiry meanwhile adds to the count, latched when the signal is taken. The count stops at
// DELAYTIMER_MAX. A timer that has told nothing answers 0, a SIGEV_NONE one too.
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <time.h>
#include <limits.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static int r;
static timer_t id;
static void h(int sig) { ps("h"); pd(sig); pd(timer_getoverrun(id)); }
static void set(struct itimerspec *v, long vs, long vn, long is, long in) {
    v->it_value.tv_sec = vs; v->it_value.tv_nsec = vn; v->it_interval.tv_sec = is; v->it_interval.tv_nsec = in;
}
static void sleep_for(long s, long ns) { struct timespec t; t.tv_sec = s; t.tv_nsec = ns; nanosleep(&t, NULL); }
int main(void) {
    struct sigaction a;
    struct sigevent ev;
    struct itimerspec v;
    struct timespec t;
    sigset_t m, u2, p;
    siginfo_t si;
    timer_t none, many;

    memset(&a, 0, sizeof a); a.sa_handler = h; sigemptyset(&a.sa_mask); sigaction(SIGUSR1, &a, NULL);
    memset(&ev, 0, sizeof ev); ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = SIGUSR1;
    timer_create(CLOCK_MONOTONIC, &ev, &id);
    pd(timer_getoverrun(id)); eol();

    set(&v, 0, 100000000L, 0, 100000000L); timer_settime(id, 0, &v, NULL);
    sleep_for(0, 550000000L); E(pause()); pd(timer_getoverrun(id)); E(pause()); eol();

    sigemptyset(&m); sigaddset(&m, SIGUSR1); sigprocmask(SIG_BLOCK, &m, NULL);
    timer_settime(id, 0, &v, NULL);
    sleep_for(1, 50000000L); E(sigwaitinfo(&m, &si)); pd(si.si_code); pd(timer_getoverrun(id)); eol();

    timer_settime(id, 0, &v, NULL);
    sigemptyset(&u2); sigaddset(&u2, SIGUSR2); t.tv_sec = 0; t.tv_nsec = 350000000L;
    E(sigtimedwait(&u2, &si, &t)); sigpending(&p); pd(sigismember(&p, SIGUSR1)); pd(timer_getoverrun(id));
    E(sigwaitinfo(&m, &si)); pd(timer_getoverrun(id)); eol();
    set(&v, 0, 0, 0, 0); timer_settime(id, 0, &v, NULL);

    timer_create(CLOCK_MONOTONIC, &ev, &many);
    set(&v, 0, 1000000L, 0, 1000000L); timer_settime(many, 0, &v, NULL);
    sleep_for(1, 0); E(sigwaitinfo(&m, &si)); pd(timer_getoverrun(many) == DELAYTIMER_MAX); timer_delete(many); eol();

    set(&v, 0, 100000000L, 0, 100000000L); timer_settime(id, 0, &v, NULL);
    sleep_for(0, 350000000L); sigprocmask(SIG_UNBLOCK, &m, NULL); E(pause()); eol();

    ev.sigev_notify = SIGEV_NONE; timer_create(CLOCK_MONOTONIC, &ev, &none);
    timer_settime(none, 0, &v, NULL); sleep_for(0, 550000000L); pd(timer_getoverrun(none)); eol();
    return 0;
}
