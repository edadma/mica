/* select: pselect with the time as seconds and microseconds and the mask of blocked signals left
   alone (POSIX.1-2024 select, docs/libc.md § Polling). *timeout is not written; a tv_usec outside
   [0, 1e6) is, like a negative tv_sec, no time: -1 with errno EINVAL where the call must wait. */
#include <sys/select.h>

int select(int nfds, fd_set *restrict readfds, fd_set *restrict writefds, fd_set *restrict errorfds,
           struct timeval *restrict timeout)
{
    struct timespec t;

    if (!timeout)
        return pselect(nfds, readfds, writefds, errorfds, 0, 0);
    t.tv_sec = timeout->tv_sec;
    t.tv_nsec = timeout->tv_usec < 0 || timeout->tv_usec >= 1000000L ? -1 : timeout->tv_usec * 1000;
    return pselect(nfds, readfds, writefds, errorfds, &t, 0);
}
