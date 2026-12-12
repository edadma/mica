/* poll: which of fds[0] to fds[nfds - 1] are ready, waiting up to timeout milliseconds for one, for
   ever where timeout is negative (POSIX.1-2024 poll, docs/libc.md § Polling). It is ppoll with that
   time and the mask of blocked signals left alone. */
#include <poll.h>

int poll(struct pollfd fds[], nfds_t nfds, int timeout)
{
    struct timespec t;

    if (timeout < 0)
        return ppoll(fds, nfds, 0, 0);
    t.tv_sec = timeout / 1000;
    t.tv_nsec = timeout % 1000 * 1000000L;
    return ppoll(fds, nfds, &t, 0);
}
