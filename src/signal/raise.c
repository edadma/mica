/* raise: sends the signal sig to the program itself (C99 §7.14.2.1, POSIX.1-2024). A number that is
   no signal answers -1 with errno EINVAL. In a program that uses POSIX's signals — one that has
   called sigaction, sigprocmask or another function that needs the mask of blocked signals — the
   signal goes through __yalibc_sig_send (its member says what happens: a blocked signal is left
   pending, a handler runs with its mask). In any other no signal is blocked and every handler is
   signal's, so:

   - a signal ignored (SIG_IGN) answers 0 and does nothing; so does one at SIG_DFL whose default
     action does nothing (SIGCHLD, SIGURG, SIGWINCH, SIGCONT, and SIGTSTP, SIGTTIN and SIGTTOU, whose
     stop a process of an orphaned group is not allowed);
   - a signal at SIG_DFL otherwise ends the program abnormally, flushing nothing and calling no
     atexit function: SIGABRT through the _abort stub, as abort does, and any other through _exit
     with 128 + sig, the status a host shell reports for a death by that signal. SIGSTOP stops the
     process, which nothing can continue: it waits for ever;
   - a handler is first reset to SIG_DFL, then called with sig (§7.14.1.1p3 leaves to the
     implementation whether to reset or to block; this resets every signal, SIGILL too), and when
     it returns raise answers 0.

   Derived from PDCLib's platform/example/functions/signal/raise.c (PDCLib, the Public Domain C
   Library, by Martin Baute and contributors, CC0 1.0, https://github.com/DevSolar/pdclib at commit
   38b588d2f97ca5346ebebfd01f05f318ef116692), where an unknown number ended the program and the
   default action wrote a message first. */
#include <signal.h>
#include <errno.h>
#include "__port.h"
#include "__signal.h"

struct sigaction __yalibc_sigactions[__YALIBC_NSIG];
void (*__yalibc_sig_hook)(int sig, int discard);

int raise(int sig)
{
    void (*h)(int);

    if (!__YALIBC_IS_SIGNAL(sig)) {
        errno = EINVAL;
        return -1;
    }
    if (__yalibc_sig_hook) {
        __yalibc_sig_hook(sig, 0);
        return 0;
    }
    h = __yalibc_sigactions[sig].sa_handler;
    if (h == SIG_DFL) {
        if (sig < 32 && (__YALIBC_SIG_DFL_IGNORED_LOW >> sig & 1))
            return 0;
        if (sig == SIGSTOP)
            for (;;)
                ;
        if (sig == SIGABRT)
            _abort();
        _exit(128 + sig);
    }
    if (h != SIG_IGN) {
        __yalibc_sigactions[sig].sa_handler = SIG_DFL;
        h(sig);
    }
    return 0;
}
