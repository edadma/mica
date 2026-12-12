/* sendmsg: send a message, with its address and ancillary data (POSIX.1-2024 sendmsg, docs/libc.md
   § Sockets). No descriptor is a socket here: -1 with errno EBADF or ENOTSOCK, and no SIGPIPE. */
#include <sys/socket.h>

ssize_t sendmsg(int socket, const struct msghdr *message, int flags)
{
    (void)message;
    (void)flags;
    return __yalibc_notsock(socket);
}
