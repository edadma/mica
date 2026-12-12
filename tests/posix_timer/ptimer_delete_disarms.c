// timer_delete disarms the timer: an armed timer deleted tells nothing, a periodic one deleted in
// its own handler tells no more, and its id is the next timer_create's. A signal the timer sent
// that is still pending stays pending, taken as an ordinary sending (SI_USER).
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static int r;
static timer_t id;
static void h(int sig) { ps("h"); pd(sig); pd(timer_delete(id)); }
static void set(struct itimerspec *v, long vs, long vn, long is) {
    v->it_value.tv_sec = vs; v->it_value.tv_nsec = vn; v->it_interval.tv_sec = is; v->it_interval.tv_nsec = 0;
}
int main(void) {
    struct sigaction a;
    struct sigevent ev;
    struct itimerspec v;
    struct timespec t;
    sigset_t m, u2, p;
    siginfo_t si;
    timer_t again;

    sigemptyset(&m); sigaddset(&m, SIGUSR1); sigprocmask(SIG_BLOCK, &m, NULL);
    memset(&ev, 0, sizeof ev); ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = SIGUSR1;
    timer_create(CLOCK_MONOTONIC, &ev, &id);
    set(&v, 1, 0, 0); timer_settime(id, 0, &v, NULL); E(timer_delete(id));
    t.tv_sec = 2; t.tv_nsec = 0; E(sigtimedwait(&m, &si, &t)); eol();

    E(timer_create(CLOCK_MONOTONIC, &ev, &again)); pd(again == id);
    set(&v, 0, 500000000L, 0); timer_settime(again, 0, &v, NULL);
    sigemptyset(&u2); sigaddset(&u2, SIGUSR2); t.tv_sec = 1; E(sigtimedwait(&u2, &si, &t));
    sigpending(&p); pd(sigismember(&p, SIGUSR1)); E(timer_delete(again)); sigpending(&p); pd(sigismember(&p, SIGUSR1));
    E(sigwaitinfo(&m, &si)); pd(si.si_code); eol();

    memset(&a, 0, sizeof a); a.sa_handler = h; sigemptyset(&a.sa_mask); sigaction(SIGUSR1, &a, NULL);
    sigprocmask(SIG_UNBLOCK, &m, NULL);
    timer_create(CLOCK_MONOTONIC, &ev, &id);
    set(&v, 0, 500000000L, 1); timer_settime(id, 0, &v, NULL); E(pause());
    t.tv_sec = 3; E(sigtimedwait(&u2, &si, &t)); E(timer_gettime(id, &v)); eol();
    return 0;
}
