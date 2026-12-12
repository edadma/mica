/* __yalibc_poll_wait: the wait ppoll and pselect make with no descriptor ready (docs/libc.md
   § Polling). Nothing can make a descriptor ready while it waits — no other process writes, and a
   terminal already counts as ready — so it waits for the interval *timeout on CLOCK_MONOTONIC and
   answers 0, or for ever where timeout is null. alarm's SIGALRM is sent here, as in each wait of
   the library; once a handler has run, the count of them no longer caught, it answers -1 with errno
   EINTR. A timeout whose tv_sec is negative or whose tv_nsec is outside [0, 1e9) is -1 with EINVAL.
   Where the clock cannot be read the interval counts as passed. */
#include <signal.h>
#include <errno.h>
#include "__signal.h"
#include "__time.h"

int __yalibc_poll_wait(const struct timespec *timeout, unsigned caught)
{
    struct timespec until;

    if (timeout) {
        if (timeout->tv_sec < 0 || timeout->tv_nsec < 0 || timeout->tv_nsec >= 1000000000L) {
            errno = EINVAL;
            return -1;
        }
        if (clock_gettime(CLOCK_MONOTONIC, &until) != 0)
            return 0;
        until.tv_sec += timeout->tv_sec;
        until.tv_nsec += timeout->tv_nsec;
        if (until.tv_nsec >= 1000000000L) {
            until.tv_nsec -= 1000000000L;
            until.tv_sec++;
        }
    }
    for (;;) {
        if (__yalibc_sig_caught != caught) {
            errno = EINTR;
            return -1;
        }
        if (!__yalibc_sig_wait(timeout ? &until : 0))
            return 0;
    }
}
