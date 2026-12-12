// sigwait, sigwaitinfo and sigtimedwait take the lowest pending signal of the set and leave the
// others; with none pending sigtimedwait is EAGAIN once its time has passed and EINVAL for a time
// that is none, looked at only when it must wait. alarm answers what was left of the alarm before,
// rounded up, and its SIGALRM comes where the library waits: sigwaitinfo takes it when blocked,
// pause and sigsuspend end with EINTR once its handler has run, sigtimedwait is EINTR when the
// handler runs while it waits and EAGAIN when its own time comes first. sigsuspend delivers a pending
// signal its mask lets through and puts the mask back.
#include "test.h"
#include "fd_prelude.h"
#define nl() eol()
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static void h(int sig) { ps("h"); pd(sig); }
int main(void) {
    sigset_t m, e, p;
    siginfo_t si;
    struct timespec t;
    struct sigaction a;
    int sig, r;

    sigemptyset(&m); sigaddset(&m, SIGUSR1); sigaddset(&m, SIGUSR2); sigaddset(&m, SIGALRM);
    sigprocmask(SIG_BLOCK, &m, NULL);
    raise(SIGUSR2); raise(SIGUSR1);
    sig = 0; pd(sigwait(&m, &sig)); pd(sig);
    memset(&si, 0x55, sizeof si); E(sigwaitinfo(&m, &si)); pd(si.si_signo); pd(si.si_code); pd(si.si_pid); nl();
    sigpending(&p); pd(p == 0); nl();

    t.tv_sec = 0; t.tv_nsec = 1000000; E(sigtimedwait(&m, &si, &t));
    t.tv_sec = 0; t.tv_nsec = 0; E(sigtimedwait(&m, NULL, &t));
    t.tv_nsec = 1000000000L; E(sigtimedwait(&m, &si, &t));
    t.tv_nsec = -1; E(sigtimedwait(&m, &si, &t));
    t.tv_sec = -1; t.tv_nsec = 0; E(sigtimedwait(&m, &si, &t)); nl();
    raise(SIGUSR1); t.tv_sec = 0; t.tv_nsec = -1; E(sigtimedwait(&m, NULL, &t)); nl();
    raise(SIGUSR1); sigemptyset(&e); sigaddset(&e, SIGUSR2); t.tv_sec = 0; t.tv_nsec = 0;
    E(sigtimedwait(&e, &si, &t)); sigpending(&p); pd(sigismember(&p, SIGUSR1)); nl();
    sigwait(&m, &sig);

    pd(alarm(0)); pd(alarm(100)); pd(alarm(1)); nl();
    E(sigwaitinfo(&m, &si)); pd(si.si_signo); pd(alarm(0)); nl();
    alarm(2); t.tv_sec = 0; t.tv_nsec = 1000000; E(sigtimedwait(&m, &si, &t)); pd(alarm(0)); nl();

    memset(&a, 0, sizeof a); a.sa_handler = h; sigemptyset(&a.sa_mask); sigaction(SIGALRM, &a, NULL);
    sigemptyset(&e); sigprocmask(SIG_SETMASK, &e, NULL);
    alarm(1); E(pause()); pd(alarm(0)); nl();

    sigaction(SIGUSR1, &a, NULL);
    sigprocmask(SIG_BLOCK, &m, NULL); raise(SIGUSR1);
    sigemptyset(&e); sigaddset(&e, SIGINT);
    E(sigsuspend(&e)); sigprocmask(SIG_BLOCK, NULL, &p); pd(p == m); nl();
    alarm(1); E(sigsuspend(&e)); sigprocmask(SIG_BLOCK, NULL, &p); pd(p == m); nl();

    sigemptyset(&e); sigaddset(&e, SIGUSR2); sigprocmask(SIG_SETMASK, &e, NULL);
    alarm(1); t.tv_sec = 5; t.tv_nsec = 0; E(sigtimedwait(&e, &si, &t)); nl();
    return 0;
}
