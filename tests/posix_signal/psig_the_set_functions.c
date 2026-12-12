// sigemptyset, sigfillset, sigaddset, sigdelset and sigismember: a full set holds the 35 signals,
// the realtime ones too, and nothing else; adding twice and deleting what is absent are no errors;
// a number that is no signal (0, 16, 27, 29, 30, 40, 64, negative) is -1 with EINVAL and leaves
// the set alone.
#include "test.h"
#include "fd_prelude.h"
#define nl() eol()
#include <signal.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static void pset(const sigset_t *s) { int i; for (i = 1; i < 40; i++) if (sigismember(s, i) == 1) pd(i); nl(); }
int main(void) {
    sigset_t s;
    int i, n = 0, r;

    memset(&s, 0xFF, sizeof s);
    pd(sigemptyset(&s)); pset(&s);
    pd(sigfillset(&s)); pset(&s);
    for (i = 1; i < 40; i++) n += sigismember(&s, i) == 1;
    pd(n); nl();
    sigemptyset(&s);
    E(sigaddset(&s, SIGINT)); E(sigaddset(&s, SIGRTMAX)); E(sigaddset(&s, SIGHUP)); E(sigaddset(&s, SIGINT)); pset(&s);
    E(sigismember(&s, SIGINT)); E(sigismember(&s, SIGQUIT)); E(sigismember(&s, SIGRTMAX)); nl();
    E(sigdelset(&s, SIGINT)); E(sigdelset(&s, SIGTERM)); pset(&s);
    E(sigaddset(&s, 0)); E(sigaddset(&s, 16)); E(sigaddset(&s, 40)); E(sigaddset(&s, -1)); E(sigaddset(&s, 27)); nl();
    E(sigdelset(&s, 0)); E(sigdelset(&s, 29)); E(sigdelset(&s, 40)); E(sigdelset(&s, -2)); nl();
    E(sigismember(&s, 0)); E(sigismember(&s, 30)); E(sigismember(&s, 40)); E(sigismember(&s, 64)); E(sigismember(&s, -1)); nl();
    pset(&s);
    pd(sizeof(sigset_t)); nl();
    return 0;
}
