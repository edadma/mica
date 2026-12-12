/* sigsuspend: makes *sigmask the mask of blocked signals and waits until a signal's handler has run,
   then puts the mask back and answers -1 with errno EINTR (POSIX.1-2024). A pending signal the new
   mask lets through is delivered at once and ends the wait; after that only alarm's SIGALRM and the
   timers' signals can arrive (README.md § Porting), and where they are blocked by *sigmask, ignored
   or never set the wait has no end. A signal whose action ends the program ends it. */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

int sigsuspend(const sigset_t *sigmask)
{
    sigset_t old = __yalibc_sig_mask;
    unsigned caught = __yalibc_sig_caught;

    pthread_sigmask(SIG_SETMASK, sigmask, 0);
    while (__yalibc_sig_caught == caught)
        __yalibc_sig_wait(0);
    pthread_sigmask(SIG_SETMASK, &old, 0);
    errno = EINTR;
    return -1;
}
