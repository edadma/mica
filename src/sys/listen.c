/* listen: mark a socket as accepting connections (POSIX.1-2024 listen, docs/libc.md § Sockets). No
   descriptor is a socket here: -1 with errno EBADF or ENOTSOCK. */
#include <sys/socket.h>

int listen(int socket, int backlog)
{
    (void)backlog;
    return __yalibc_notsock(socket);
}
