/* sigaction: reads into *oact, where oact is not null, the handling of the signal sig, then makes
   *act its handling, where act is not null (POSIX.1-2024). The handling is the table signal and
   raise share: the handler, the signals blocked while it runs and the flags — SA_RESETHAND,
   SA_NODEFER and SA_SIGINFO act as raise's member says; SA_RESTART, SA_ONSTACK, SA_NOCLDSTOP and
   SA_NOCLDWAIT are kept and answered back, with nothing here for them to change (no call is
   interrupted, sigaltstack fails, no child exists). A number that is no signal answers -1 with
   errno EINVAL; so does setting SIGKILL's or SIGSTOP's handling, which may only be read. A handling
   that ignores the signal discards what is pending of it (XSH 2.4.3). */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

int sigaction(int sig, const struct sigaction *restrict act, struct sigaction *restrict oact)
{
    struct sigaction *a, new;

    if (!__YALIBC_IS_SIGNAL(sig) || (act && (sig == SIGKILL || sig == SIGSTOP))) {
        errno = EINVAL;
        return -1;
    }
    a = &__yalibc_sigactions[sig];
    if (act)
        new = *act;
    if (oact)
        *oact = *a;
    if (act) {
        *a = new;
        __yalibc_sig_full();
        __yalibc_sig_hook(sig, 1);
    }
    return 0;
}
