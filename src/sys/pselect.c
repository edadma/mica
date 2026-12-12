/* pselect: which of the descriptors below nfds in *readfds are ready to read and in *writefds to
   write, and which in *errorfds have an exceptional condition, waiting up to *timeout for one, with
   *sigmask the mask of blocked signals for the call (POSIX.1-2024 pselect, docs/libc.md § Polling).
   Every open descriptor is ready both ways, as in ppoll, and none has an exceptional condition: the
   read and write sets stay as given, *errorfds loses each descriptor below nfds, and the answer is
   the count of descriptors in the read and write sets, one in both counted twice. With none it
   waits, as ppoll does: 0 once *timeout has passed, never for a null one, or -1 with errno EINTR
   once a signal's handler has run and EINVAL for a timeout that is no time. Before anything else it
   answers -1 with errno EINVAL for an nfds below 0 or above FD_SETSIZE, and EBADF where a set names
   a descriptor that is not open. A failure leaves the sets as given. */
#include <sys/select.h>
#include <errno.h>
#include <unistd.h>
#include "__signal.h"
#include "__time.h"

int pselect(int nfds, fd_set *restrict readfds, fd_set *restrict writefds, fd_set *restrict errorfds,
            const struct timespec *restrict timeout, const sigset_t *restrict sigmask)
{
    unsigned caught = __yalibc_sig_caught;
    sigset_t old;
    int saved = errno, n = 0, fd;

    if (nfds < 0 || nfds > FD_SETSIZE) {
        errno = EINVAL;
        return -1;
    }
    for (fd = 0; fd < nfds; fd++) {
        int in = (readfds && FD_ISSET(fd, readfds)) + (writefds && FD_ISSET(fd, writefds));

        if (in || (errorfds && FD_ISSET(fd, errorfds))) {
            if (!isatty(fd) && errno == EBADF)
                return -1;
            n += in;
        }
    }
    errno = saved;
    if (sigmask)
        pthread_sigmask(SIG_SETMASK, sigmask, &old);
    if (!n)
        n = __yalibc_poll_wait(timeout, caught);
    if (sigmask)
        pthread_sigmask(SIG_SETMASK, &old, 0);
    if (n >= 0 && errorfds)
        for (fd = 0; fd < nfds; fd++)
            FD_CLR(fd, errorfds);
    return n;
}
