/* signal: makes func, SIG_DFL or SIG_IGN the handling of the signal sig and answers the handling it
   replaces, SIG_DFL for one never set (C99 §7.14.1.1). The handler is one sigaction would set with
   no mask and SA_RESETHAND | SA_NODEFER: reset to SIG_DFL before it runs, nothing blocked meanwhile.
   A number that is no signal, SIGKILL, SIGSTOP or func SIG_ERR answers SIG_ERR with errno EINVAL
   and changes nothing. A handling that ignores the signal discards what is pending of it (XSH
   2.4.3). Derived from PDCLib's platform/example/functions/signal/signal.c (PDCLib, the Public
   Domain C Library, by Martin Baute and contributors, CC0 1.0, https://github.com/DevSolar/pdclib
   at commit 38b588d2f97ca5346ebebfd01f05f318ef116692), its six variables made one table. */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

void (*signal(int sig, void (*func)(int)))(int)
{
    struct sigaction *a;
    void (*old)(int);

    if (!__YALIBC_IS_SIGNAL(sig) || sig == SIGKILL || sig == SIGSTOP || func == SIG_ERR) {
        errno = EINVAL;
        return SIG_ERR;
    }
    a = &__yalibc_sigactions[sig];
    old = a->sa_handler;
    a->sa_handler = func;
    a->sa_mask = 0;
    a->sa_flags = SA_RESETHAND | SA_NODEFER;
    if (__yalibc_sig_hook)
        __yalibc_sig_hook(sig, 1);
    return old;
}
