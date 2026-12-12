// psiginfo writes the message of the signal a siginfo_t tells of whatever it was sent with: for one
// sigqueue queued with a value and sigwaitinfo took (si_code SI_QUEUE, the value kept), and for one
// handed to an SA_SIGINFO handler, it writes "message: text" as psignal does for the number, the
// prefix left out when it is empty or null; the siginfo_t is untouched and errno, set to 0 before,
// is still 0 after.
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static void show(const siginfo_t *si) { pd(si->si_signo); pd(si->si_code); pd(si->si_value.sival_int); }
static void info(int sig, siginfo_t *si, void *ctx) {
    (void)ctx;
    ps("i"); pd(sig); errno = 0; psiginfo(si, "handler"); pd(errno); show(si);
}
int main(void) {
    struct sigaction a;
    sigset_t m;
    siginfo_t si;
    union sigval v;
    int r;

    sigemptyset(&m); sigaddset(&m, SIGRTMIN); sigaddset(&m, SIGUSR1);
    sigprocmask(SIG_BLOCK, &m, NULL);
    v.sival_int = 1234; pd(sigqueue(getpid(), SIGRTMIN, v));
    v.sival_int = -5; pd(sigqueue(getpid(), SIGUSR1, v)); eol();

    memset(&si, 0x55, sizeof si);
    E(sigwaitinfo(&m, &si)); show(&si);
    errno = 0; psiginfo(&si, "queued"); psiginfo(&si, ""); psiginfo(&si, NULL); pd(errno); show(&si); eol();
    E(sigwaitinfo(&m, &si)); show(&si);
    errno = 0; psiginfo(&si, "rt"); pd(errno); show(&si); eol();

    memset(&a, 0, sizeof a); a.sa_sigaction = info; sigemptyset(&a.sa_mask); a.sa_flags = SA_SIGINFO;
    sigaction(SIGRTMIN + 1, &a, NULL);
    v.sival_int = 9; E(sigqueue(getpid(), SIGRTMIN + 1, v)); eol();
    return 0;
}
