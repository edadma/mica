// alarm(1) and a sigtimedwait of one second end together as nearly as a program can say it: the
// alarm, set first, is the earlier by the time between the two calls, and a signal that arrives no
// later than the timeout is the wait's answer. So with SIGALRM blocked and in the set sigtimedwait
// answers it, its siginfo_t filled, and no alarm is left; blocked and not in the set it stays pending
// and the wait is EAGAIN; ignored it is discarded and the wait is EAGAIN; handled it is EINTR. An
// alarm whose time passed while the program slept is sent by a wait of no time at all, which answers
// it rather than EAGAIN — and not before, a sleep being no wait for a signal.
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static void h(int sig) { ps("h"); pd(sig); }
int main(void) {
    sigset_t m, u, p;
    siginfo_t si;
    struct timespec t, nap;
    struct sigaction a;
    int sig, r;

    sigemptyset(&m); sigaddset(&m, SIGALRM); sigaddset(&m, SIGUSR1);
    sigemptyset(&u); sigaddset(&u, SIGUSR1);
    sigprocmask(SIG_BLOCK, &m, NULL);
    t.tv_sec = 1; t.tv_nsec = 0;

    memset(&si, 0x55, sizeof si);
    alarm(1); E(sigtimedwait(&m, &si, &t)); pd(si.si_signo); pd(si.si_code); pd(si.si_pid); pd(alarm(0));
    sigpending(&p); pd(p == 0); eol();

    alarm(1); E(sigtimedwait(&u, &si, &t)); sigpending(&p); pd(sigismember(&p, SIGALRM)); pd(alarm(0));
    sig = 0; pd(sigwait(&m, &sig)); pd(sig); eol();

    memset(&a, 0, sizeof a); a.sa_handler = SIG_IGN; sigemptyset(&a.sa_mask); sigaction(SIGALRM, &a, NULL);
    sigprocmask(SIG_SETMASK, &u, NULL);
    alarm(1); E(sigtimedwait(&u, &si, &t)); sigpending(&p); pd(sigismember(&p, SIGALRM)); pd(alarm(0)); eol();

    a.sa_handler = h; sigaction(SIGALRM, &a, NULL);
    alarm(1); E(sigtimedwait(&u, &si, &t)); pd(alarm(0)); eol();

    sigprocmask(SIG_BLOCK, &m, NULL);
    nap.tv_sec = 1; nap.tv_nsec = 500000000L;
    alarm(1); pd(nanosleep(&nap, NULL)); sigpending(&p); pd(sigismember(&p, SIGALRM));
    t.tv_sec = 0; memset(&si, 0x55, sizeof si);
    E(sigtimedwait(&m, &si, &t)); pd(si.si_signo); pd(alarm(0)); eol();
    E(sigtimedwait(&m, &si, &t)); eol();
    return 0;
}
