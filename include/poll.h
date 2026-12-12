/* Waiting for descriptors to be ready (POSIX.1-2024 poll.h, docs/libc.md § Polling). sigset_t and
   struct timespec come with signal.h and time.h, whose symbols POSIX lets this header show. */
#ifndef _POLL_H
#define _POLL_H

#include <signal.h>

/* One descriptor asked about: the events wanted, and those found. A negative fd is passed over. */
struct pollfd {
    int fd;
    short events;
    short revents;
};

/* A count of struct pollfd. */
typedef unsigned int nfds_t;

/* events and revents: data to read (normal, priority band, high priority), room to write (normal,
   priority band); revents alone: an error, a hangup, an fd that is not open. */
#define POLLIN 0x001
#define POLLPRI 0x002
#define POLLOUT 0x004
#define POLLERR 0x008
#define POLLHUP 0x010
#define POLLNVAL 0x020
#define POLLRDNORM 0x040
#define POLLRDBAND 0x080
#define POLLWRNORM 0x100
#define POLLWRBAND 0x200

int poll(struct pollfd fds[], nfds_t nfds, int timeout);
int ppoll(struct pollfd fds[], nfds_t nfds, const struct timespec *restrict timeout,
          const sigset_t *restrict sigmask);

#endif
