/* sendto: send on a socket, to an address (POSIX.1-2024 sendto, docs/libc.md § Sockets). No
   descriptor is a socket here: -1 with errno EBADF or ENOTSOCK, and no SIGPIPE. */
#include <sys/socket.h>

ssize_t sendto(int socket, const void *message, size_t length, int flags,
               const struct sockaddr *dest_addr, socklen_t dest_len)
{
    (void)message;
    (void)length;
    (void)flags;
    (void)dest_addr;
    (void)dest_len;
    return __yalibc_notsock(socket);
}
