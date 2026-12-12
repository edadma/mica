/* Waiting for sets of descriptors to be ready (POSIX.1-2024 sys/select.h, docs/libc.md § Polling).
   time_t, suseconds_t, sigset_t and struct timespec come with signal.h, sys/types.h and time.h, whose
   symbols POSIX lets this header show. */
#ifndef _SYS_SELECT_H
#define _SYS_SELECT_H

#include <signal.h>

/* A time as seconds and microseconds, tv_usec from 0 to 999,999; sys/time.h's too, under the same
   guard. */
#ifndef __YALIBC_STRUCT_TIMEVAL
#define __YALIBC_STRUCT_TIMEVAL
struct timeval {
    time_t tv_sec;
    suseconds_t tv_usec;
};
#endif

/* The descriptors a set holds, 0 to FD_SETSIZE - 1, a bit each. */
#define FD_SETSIZE 64

#ifndef __YALIBC_FD_SET
#define __YALIBC_FD_SET
typedef struct {
    unsigned long __yalibc_bits[2];
} fd_set;

#define FD_ZERO(set) ((void)((set)->__yalibc_bits[0] = (set)->__yalibc_bits[1] = 0))
#define FD_SET(fd, set) ((void)((set)->__yalibc_bits[(fd) >> 5] |= 1UL << ((fd) & 31)))
#define FD_CLR(fd, set) ((void)((set)->__yalibc_bits[(fd) >> 5] &= ~(1UL << ((fd) & 31))))
#define FD_ISSET(fd, set) ((int)((set)->__yalibc_bits[(fd) >> 5] >> ((fd) & 31) & 1))
#endif

int pselect(int nfds, fd_set *restrict readfds, fd_set *restrict writefds, fd_set *restrict errorfds,
            const struct timespec *restrict timeout, const sigset_t *restrict sigmask);
int select(int nfds, fd_set *restrict readfds, fd_set *restrict writefds, fd_set *restrict errorfds,
           struct timeval *restrict timeout);

#endif
