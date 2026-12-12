/* shutdown: end a socket's sending, receiving or both (POSIX.1-2024 shutdown, docs/libc.md
   § Sockets). No descriptor is a socket here: -1 with errno EBADF or ENOTSOCK. */
#include <sys/socket.h>

int shutdown(int socket, int how)
{
    (void)how;
    return __yalibc_notsock(socket);
}
