/* socket: make a socket (POSIX.1-2024 socket, docs/libc.md § Sockets). The core supports no address
   family: -1 with errno EAFNOSUPPORT, whatever the domain. */
#include <errno.h>
#include <sys/socket.h>

int socket(int domain, int type, int protocol)
{
    (void)domain;
    (void)type;
    (void)protocol;
    errno = EAFNOSUPPORT;
    return -1;
}
