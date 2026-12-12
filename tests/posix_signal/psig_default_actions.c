// At SIG_DFL, SIGCHLD, SIGURG and SIGWINCH are ignored, SIGCONT continues what already runs, and
// SIGTSTP, SIGTTIN and SIGTTOU are discarded, the process's group being orphaned: raise answers 0
// and the program goes on. A signal whose default ends the program stays pending while blocked and
// ends it, with 128 + its number, when the mask lets it through.
#include "test.h"
#include "fd_prelude.h"
#define nl() eol()
#include <signal.h>
int main(void) {
    sigset_t m;

    pd(raise(SIGCHLD)); pd(raise(SIGURG)); pd(raise(SIGWINCH)); pd(raise(SIGCONT)); pd(raise(SIGTSTP)); pd(raise(SIGTTIN));
    pd(raise(SIGTTOU)); nl();
    sigemptyset(&m); sigaddset(&m, SIGHUP); sigprocmask(SIG_BLOCK, &m, NULL);
    pd(raise(SIGHUP)); ps("pending"); nl();
    fflush(stdout);
    sigprocmask(SIG_UNBLOCK, &m, NULL);
    ps("not reached"); nl();
    return 0;
}
