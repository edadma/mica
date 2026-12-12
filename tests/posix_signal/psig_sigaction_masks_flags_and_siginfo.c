// sigaction: a handling never set reads as SIG_DFL with no flag and no mask; a handler runs with
// the signal itself and sa_mask blocked and the mask put back after, and stays set; SA_NODEFER
// leaves the signal unblocked, SA_RESETHAND puts SIG_DFL back before the handler runs (SA_SIGINFO
// cleared with it); an SA_SIGINFO handler is given the signal's siginfo_t (SI_USER, process 1, user
// 0) and a ucontext_t holding the mask it interrupted. A signal blocked inside a handler and sent
// there is delivered when the handler returns, one not blocked at once. SIGKILL's and SIGSTOP's
// handling can be read and not set; a number that is no signal is EINVAL. signal and sigaction
// share the table, signal's handler being SA_RESETHAND | SA_NODEFER. Ignoring a signal — SIG_IGN,
// or SIG_DFL where the default ignores — discards what is pending of it.
#include "test.h"
#include "fd_prelude.h"
#define nl() eol()
#include <signal.h>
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
static void h(int sig) { ps("h"); pd(sig); pmask(); }
static int once;
static void nest(int sig) {
    ps("n"); pd(sig); pmask();
    if (!once++) { raise(SIGUSR2); raise(SIGUSR1); }
    ps("e ");
}
static void info(int sig, siginfo_t *si, void *ctx) {
    ucontext_t *uc = ctx;
    ps("i"); pd(sig); pd(si->si_signo); pd(si->si_code); pd(si->si_pid); pd(si->si_uid); pd(si->si_value.sival_int);
    pd(si->si_errno); pmask();
    pd(sigismember(&uc->uc_sigmask, SIGINT)); pd(sigismember(&uc->uc_sigmask, sig)); pd(uc->uc_link == 0);
}
int main(void) {
    struct sigaction a, o;
    sigset_t m, p;
    int r;

    E(sigaction(SIGUSR1, NULL, &o)); pd(o.sa_handler == SIG_DFL); pd(o.sa_flags); pd(o.sa_mask == 0); nl();

    memset(&a, 0, sizeof a);
    a.sa_handler = h; sigemptyset(&a.sa_mask); sigaddset(&a.sa_mask, SIGINT); sigaddset(&a.sa_mask, SIGTERM); a.sa_flags = 0;
    E(sigaction(SIGUSR1, &a, &o)); pd(o.sa_handler == SIG_DFL); nl();
    pd(raise(SIGUSR1)); pmask(); pd(raise(SIGUSR1)); nl();
    E(sigaction(SIGUSR1, NULL, &o)); pd(o.sa_handler == h); pd(o.sa_flags); pd(sigismember(&o.sa_mask, SIGTERM));
    pd(sigismember(&o.sa_mask, SIGUSR1)); nl();

    a.sa_handler = h; sigemptyset(&a.sa_mask); a.sa_flags = SA_NODEFER | SA_RESETHAND;
    sigaction(SIGUSR2, &a, NULL); pd(raise(SIGUSR2));
    sigaction(SIGUSR2, NULL, &o); pd(o.sa_handler == SIG_DFL); pd(o.sa_flags == (SA_NODEFER | SA_RESETHAND)); nl();

    a.sa_sigaction = info; sigemptyset(&a.sa_mask); a.sa_flags = SA_SIGINFO | SA_RESETHAND;
    sigaction(SIGRTMIN + 1, &a, NULL);
    sigemptyset(&m); sigaddset(&m, SIGINT); sigprocmask(SIG_SETMASK, &m, NULL);
    pd(raise(SIGRTMIN + 1));
    sigaction(SIGRTMIN + 1, NULL, &o); pd(o.sa_handler == SIG_DFL); pd(o.sa_flags == SA_RESETHAND); nl();
    sigemptyset(&m); sigprocmask(SIG_SETMASK, &m, NULL);

    a.sa_handler = nest; sigemptyset(&a.sa_mask); a.sa_flags = 0; sigaction(SIGUSR1, &a, NULL);
    a.sa_handler = h; sigaction(SIGUSR2, &a, NULL);
    pd(raise(SIGUSR1)); nl();

    a.sa_handler = h;
    E(sigaction(SIGKILL, &a, NULL)); E(sigaction(SIGSTOP, &a, NULL)); E(sigaction(SIGKILL, NULL, &o));
    pd(o.sa_handler == SIG_DFL); E(sigaction(SIGSTOP, NULL, NULL)); nl();
    E(sigaction(0, &a, NULL)); E(sigaction(16, NULL, &o)); E(sigaction(40, &a, NULL)); E(sigaction(-1, NULL, NULL)); nl();

    pd(signal(SIGUSR2, SIG_IGN) == h); sigaction(SIGUSR2, NULL, &o); pd(o.sa_handler == SIG_IGN);
    pd(o.sa_flags == (SA_RESETHAND | SA_NODEFER)); pd(raise(SIGUSR2)); nl();
    errno = 0; pd(signal(SIGKILL, h) == SIG_ERR); pd(errno);
    errno = 0; pd(signal(SIGSTOP, SIG_IGN) == SIG_ERR); pd(errno); nl();

    sigemptyset(&m); sigaddset(&m, SIGTERM); sigaddset(&m, SIGCHLD); sigprocmask(SIG_BLOCK, &m, NULL);
    a.sa_handler = h; a.sa_flags = 0; sigaction(SIGTERM, &a, NULL); sigaction(SIGCHLD, &a, NULL);
    raise(SIGTERM); raise(SIGCHLD);
    sigpending(&p); pd(sigismember(&p, SIGTERM)); pd(sigismember(&p, SIGCHLD));
    a.sa_handler = SIG_IGN; sigaction(SIGTERM, &a, NULL); signal(SIGCHLD, SIG_DFL);
    sigpending(&p); pd(sigismember(&p, SIGTERM)); pd(sigismember(&p, SIGCHLD));
    a.sa_handler = h; sigaction(SIGTERM, &a, NULL); sigaction(SIGCHLD, &a, NULL);
    sigprocmask(SIG_UNBLOCK, &m, NULL); nl();
    return 0;
}
