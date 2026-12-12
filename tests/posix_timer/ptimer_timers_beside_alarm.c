// Timers and alarm share the waits: each is told at its own time, the earlier first, whichever was
// set first — alarm's SIGALRM with si_code SI_USER, a timer's signal with SI_TIMER, a timer on
// SIGALRM too. alarm answers what is left of its own time, whatever timers there are; a timer
// answers its own whatever alarm does. poll's wait ends with EINTR once a timer's handler has run,
// and sigtimedwait takes a timer's signal due a moment before its own deadline, not EAGAIN.
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <time.h>
#include <poll.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static int r;
static void h(int sig) { ps("h"); pd(sig); }
static void set(struct itimerspec *v, long vs, long vn) {
    v->it_value.tv_sec = vs; v->it_value.tv_nsec = vn; v->it_interval.tv_sec = 0; v->it_interval.tv_nsec = 0;
}
static void take(const sigset_t *m) { siginfo_t si; E(sigwaitinfo(m, &si)); pd(si.si_code); }
int main(void) {
    struct sigaction a;
    struct sigevent ev;
    struct itimerspec v;
    struct timespec t;
    sigset_t m;
    siginfo_t si;
    timer_t u1, al;

    sigemptyset(&m); sigaddset(&m, SIGALRM); sigaddset(&m, SIGUSR1); sigprocmask(SIG_BLOCK, &m, NULL);
    memset(&ev, 0, sizeof ev); ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = SIGUSR1;
    timer_create(CLOCK_MONOTONIC, &ev, &u1);
    timer_create(CLOCK_MONOTONIC, NULL, &al);

    alarm(2); set(&v, 1, 0); timer_settime(u1, 0, &v, NULL); take(&m); take(&m); eol();
    set(&v, 2, 0); timer_settime(u1, 0, &v, NULL); alarm(1); take(&m); take(&m); eol();
    alarm(1); set(&v, 2, 0); timer_settime(al, 0, &v, NULL); take(&m); take(&m); eol();
    set(&v, 1, 0); timer_settime(al, 0, &v, NULL); alarm(2); take(&m); take(&m); eol();

    pd(alarm(5)); set(&v, 3, 0); timer_settime(u1, 0, &v, NULL); pd(alarm(5));
    set(&v, 0, 0); timer_settime(u1, 0, &v, NULL); pd(alarm(0)); eol();
    set(&v, 3, 0); timer_settime(u1, 0, &v, NULL); alarm(1); take(&m); alarm(0);
    timer_gettime(u1, &v); pd(v.it_value.tv_sec); eol();
    set(&v, 0, 0); timer_settime(u1, 0, &v, NULL);

    memset(&a, 0, sizeof a); a.sa_handler = h; sigemptyset(&a.sa_mask); sigaction(SIGUSR1, &a, NULL);
    sigemptyset(&m); sigaddset(&m, SIGUSR1); sigprocmask(SIG_UNBLOCK, &m, NULL);
    set(&v, 1, 0); timer_settime(u1, 0, &v, NULL); E(poll(NULL, 0, 5000)); eol();

    sigprocmask(SIG_BLOCK, &m, NULL);
    set(&v, 1, 0); timer_settime(u1, 0, &v, NULL); t.tv_sec = 1; t.tv_nsec = 0;
    E(sigtimedwait(&m, &si, &t)); pd(si.si_code); eol();
    return 0;
}
