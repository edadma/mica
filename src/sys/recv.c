/* recv: receive from a connected socket (POSIX.1-2024 recv, docs/libc.md § Sockets). No descriptor is
   a socket here: -1 with errno EBADF or ENOTSOCK, the buffer untouched. */
#include <sys/socket.h>

ssize_t recv(int socket, void *buffer, size_t length, int flags)
{
    (void)buffer;
    (void)length;
    (void)flags;
    return __yalibc_notsock(socket);
}
