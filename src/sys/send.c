/* send: send on a connected socket (POSIX.1-2024 send, docs/libc.md § Sockets). No descriptor is a
   socket here: -1 with errno EBADF or ENOTSOCK, and no SIGPIPE. */
#include <sys/socket.h>

ssize_t send(int socket, const void *buffer, size_t length, int flags)
{
    (void)buffer;
    (void)length;
    (void)flags;
    return __yalibc_notsock(socket);
}
