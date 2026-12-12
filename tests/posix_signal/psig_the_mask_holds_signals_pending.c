// sigprocmask and pthread_sigmask: the three hows, the old mask answered, how ignored where set is
// null and EINVAL where it is not (errno for the one, the answer for the other). A blocked signal
// raised stays pending, once however often it is raised, and sigpending shows it; one not blocked
// is delivered at once. Unblocking delivers what is pending before the call returns, the lowest
// number first. SIGKILL and SIGSTOP are never blocked, and asking is no error.
#include "test.h"
#include "fd_prelude.h"
#define nl() eol()
#include <signal.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static void h(int sig) { ps("h"); pd(sig); }
static void pset(const sigset_t *s) { int i; for (i = 1; i < 40; i++) if (sigismember(s, i) == 1) pd(i); nl(); }
static sigset_t set_of(int a, int b, int c) {
    sigset_t s;
    sigemptyset(&s);
    if (a) sigaddset(&s, a);
    if (b) sigaddset(&s, b);
    if (c) sigaddset(&s, c);
    return s;
}
int main(void) {
    sigset_t s, o;
    int r;

    signal(SIGUSR1, h); signal(SIGUSR2, h); signal(SIGINT, h); signal(SIGRTMIN, h);
    E(sigprocmask(SIG_BLOCK, NULL, &o)); pset(&o);
    s = set_of(SIGUSR1, SIGUSR2, SIGRTMIN);
    E(sigprocmask(SIG_BLOCK, &s, &o)); pset(&o);
    E(sigprocmask(77, NULL, &o)); pset(&o);
    E(sigprocmask(77, &s, &o)); nl();
    errno = 0; pd(pthread_sigmask(77, &s, NULL)); pd(errno); nl();
    pd(raise(SIGUSR2)); pd(raise(SIGRTMIN)); pd(raise(SIGUSR1)); pd(raise(SIGUSR1)); nl();
    E(sigpending(&o)); pset(&o);
    pd(raise(SIGINT)); nl();
    s = set_of(SIGUSR2, 0, 0);
    E(sigprocmask(SIG_UNBLOCK, &s, &o)); pset(&o);
    sigpending(&o); pset(&o);
    sigemptyset(&s);
    E(sigprocmask(SIG_SETMASK, &s, &o)); pset(&o);
    sigpending(&o); pset(&o);
    sigfillset(&s);
    E(sigprocmask(SIG_SETMASK, &s, NULL)); sigprocmask(SIG_SETMASK, NULL, &o); pset(&o);
    s = set_of(SIGHUP, SIGKILL, SIGSTOP);
    sigemptyset(&o);
    pd(pthread_sigmask(SIG_SETMASK, &s, NULL)); pthread_sigmask(SIG_BLOCK, NULL, &o); pset(&o);
    pd(pthread_sigmask(SIG_BLOCK, &s, NULL)); pthread_sigmask(SIG_BLOCK, NULL, &o); pset(&o);
    pd(pthread_sigmask(SIG_UNBLOCK, &s, &o)); pset(&o); pthread_sigmask(SIG_BLOCK, NULL, &o); pset(&o);
    return 0;
}
