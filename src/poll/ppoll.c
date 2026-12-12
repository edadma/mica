/* ppoll: which of fds[0] to fds[nfds - 1] are ready, waiting up to *timeout for one, with *sigmask
   the mask of blocked signals for the call (POSIX.1-2024 ppoll, docs/libc.md § Polling). Each
   revents is set: POLLNVAL for an fd that is not open; for an open one, those of POLLIN, POLLRDNORM,
   POLLOUT and POLLWRNORM its events ask for — a file is always ready both ways, as POSIX has it,
   and a terminal is reported ready, the system stubs having no way to ask whether input waits, so
   a read may still block; 0 for a negative fd. The answer is the count of fds whose revents is not
   0. With none it waits: nothing can make one ready meanwhile, so it answers 0 once *timeout has
   passed (at once for a zero one, never for a null one), or -1 with errno EINTR once a signal's
   handler has run — alarm's SIGALRM, or one that *sigmask let through — and EINVAL for a timeout
   that is no time, looked at only where it must wait. The mask is put back before it returns. */
#include <poll.h>
#include <errno.h>
#include <unistd.h>
#include "__signal.h"
#include "__time.h"

int ppoll(struct pollfd fds[], nfds_t nfds, const struct timespec *restrict timeout,
          const sigset_t *restrict sigmask)
{
    unsigned caught = __yalibc_sig_caught;
    sigset_t old;
    int saved = errno, n = 0;
    nfds_t i;

    if (sigmask)
        pthread_sigmask(SIG_SETMASK, sigmask, &old);
    for (i = 0; i < nfds; i++) {
        struct pollfd *p = &fds[i];

        p->revents = 0;
        if (p->fd < 0)
            continue;
        if (!isatty(p->fd) && errno == EBADF)
            p->revents = POLLNVAL;
        else
            p->revents = p->events & (POLLIN | POLLRDNORM | POLLOUT | POLLWRNORM);
        if (p->revents)
            n++;
    }
    errno = saved;
    if (!n)
        n = __yalibc_poll_wait(timeout, caught);
    if (sigmask)
        pthread_sigmask(SIG_SETMASK, &old, 0);
    return n;
}
