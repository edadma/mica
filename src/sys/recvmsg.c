/* recvmsg: receive a message, its address and ancillary data (POSIX.1-2024 recvmsg, docs/libc.md
   § Sockets). No descriptor is a socket here: -1 with errno EBADF or ENOTSOCK, the message untouched. */
#include <sys/socket.h>

ssize_t recvmsg(int socket, struct msghdr *message, int flags)
{
    (void)message;
    (void)flags;
    return __yalibc_notsock(socket);
}
