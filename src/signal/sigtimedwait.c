/* sigtimedwait: takes the lowest pending signal of *set, fills *info, where info is not null, with
   what it was sent with and answers its number; with none pending it waits no longer than *timeout
   (for ever where timeout is null) and answers -1 with errno EAGAIN when the time has passed, EINVAL
   for a timeout that is no time, EINTR when a handler ran meanwhile (POSIX.1-2024; the wait is
   __yalibc_sig_timedwait's). */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

int sigtimedwait(const sigset_t *restrict set, siginfo_t *restrict info, const struct timespec *restrict timeout)
{
    siginfo_t si;
    int sig = __yalibc_sig_timedwait(set, info ? info : &si, timeout);

    if (sig < 0) {
        errno = -sig;
        return -1;
    }
    return sig;
}
