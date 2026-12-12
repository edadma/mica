// sigsuspend delivers what its mask lets through to an SA_SIGINFO handler as any delivery does: the
// handler is given the signal's siginfo_t — SI_USER for raise's and alarm's, SI_QUEUE and the value
// for sigqueue's — and a ucontext_t holding the mask it interrupted, which is sigsuspend's own and
// not the one before it; it runs with that mask, the signal and sa_mask blocked. Every pending signal
// the mask lets through is delivered, the lowest first and a signal's queued sendings the oldest
// first, before sigsuspend puts the mask back and answers EINTR; one its mask blocks stays pending.
// SA_RESETHAND puts SIG_DFL back there too.
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static void pmask(void) {
    sigset_t m;
    int i;
    sigprocmask(SIG_BLOCK, NULL, &m);
    ps("[");
    for (i = 1; i < 40; i++) if (sigismember(&m, i) == 1) pd(i);
    ps("]");
}
static void info(int sig, siginfo_t *si, void *ctx) {
    ucontext_t *uc = ctx;
    ps("i"); pd(sig); pd(si->si_signo); pd(si->si_code); pd(si->si_value.sival_int); pd(si->si_pid); pmask();
    pd(sigismember(&uc->uc_sigmask, SIGINT)); pd(sigismember(&uc->uc_sigmask, SIGUSR1));
}
int main(void) {
    struct sigaction a, o;
    sigset_t m, e, p;
    union sigval v;
    int r;

    memset(&a, 0, sizeof a);
    a.sa_sigaction = info; sigemptyset(&a.sa_mask); sigaddset(&a.sa_mask, SIGTERM); a.sa_flags = SA_SIGINFO;
    sigaction(SIGUSR1, &a, NULL); sigaction(SIGUSR2, &a, NULL); sigaction(SIGALRM, &a, NULL); sigaction(SIGRTMIN, &a, NULL);
    sigemptyset(&m); sigaddset(&m, SIGUSR1); sigaddset(&m, SIGUSR2); sigaddset(&m, SIGALRM); sigaddset(&m, SIGRTMIN);
    sigprocmask(SIG_BLOCK, &m, NULL);
    sigemptyset(&e); sigaddset(&e, SIGINT);

    v.sival_int = 77; raise(SIGUSR1); pd(sigqueue(getpid(), SIGUSR2, v)); eol();
    E(sigsuspend(&e)); sigprocmask(SIG_BLOCK, NULL, &p); pd(p == m); sigpending(&p); pd(p == 0); eol();

    raise(SIGUSR1); raise(SIGUSR2); sigaddset(&e, SIGUSR2);
    E(sigsuspend(&e)); sigpending(&p); pd(sigismember(&p, SIGUSR2)); pd(sigismember(&p, SIGUSR1)); eol();
    sigdelset(&e, SIGUSR2);
    E(sigsuspend(&e)); sigpending(&p); pd(p == 0); eol();

    alarm(1); E(sigsuspend(&e)); pd(alarm(0)); eol();

    v.sival_int = 1; sigqueue(getpid(), SIGRTMIN, v); v.sival_int = 2; sigqueue(getpid(), SIGRTMIN, v);
    E(sigsuspend(&e)); sigpending(&p); pd(p == 0); eol();

    a.sa_flags = SA_SIGINFO | SA_RESETHAND; sigaction(SIGUSR1, &a, NULL);
    raise(SIGUSR1); E(sigsuspend(&e));
    sigaction(SIGUSR1, NULL, &o); pd(o.sa_handler == SIG_DFL); pd(o.sa_flags == SA_RESETHAND);
    sigprocmask(SIG_BLOCK, NULL, &p); pd(p == m); eol();
    return 0;
}
