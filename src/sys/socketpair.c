/* socketpair: make a pair of connected sockets (POSIX.1-2024 socketpair, docs/libc.md § Sockets). The
   core supports no address family: -1 with errno EAFNOSUPPORT, socket_vector left as it was. */
#include <errno.h>
#include <sys/socket.h>

int socketpair(int domain, int type, int protocol, int socket_vector[2])
{
    (void)domain;
    (void)type;
    (void)protocol;
    (void)socket_vector;
    errno = EAFNOSUPPORT;
    return -1;
}
