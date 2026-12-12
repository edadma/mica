// SIGKILL ends the program with 128 + 9 though every signal was asked to be blocked, through kill
// as through raise.
#include "test.h"
#include "fd_prelude.h"
#define nl() eol()
#include <signal.h>
#include <unistd.h>
int main(void) {
    sigset_t m;

    sigfillset(&m); sigprocmask(SIG_SETMASK, &m, NULL);
    pd(kill(getpid(), SIGTERM)); nl();
    fflush(stdout);
    kill(getpid(), SIGKILL);
    ps("not reached"); nl();
    return 0;
}
