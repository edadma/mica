/* sigwaitinfo: sigtimedwait with no timeout — the lowest pending signal of *set taken, *info filled
   where info is not null, its number answered; with none pending it waits, and answers -1 with errno
   EINTR when a handler ran meanwhile (POSIX.1-2024; the wait is __yalibc_sig_timedwait's). */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

int sigwaitinfo(const sigset_t *restrict set, siginfo_t *restrict info)
{
    siginfo_t si;
    int sig = __yalibc_sig_timedwait(set, info ? info : &si, 0);

    if (sig < 0) {
        errno = -sig;
        return -1;
    }
    return sig;
}
