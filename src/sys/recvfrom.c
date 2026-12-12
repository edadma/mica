/* recvfrom: receive from a socket, with the sender's address (POSIX.1-2024 recvfrom, docs/libc.md
   § Sockets). No descriptor is a socket here: -1 with errno EBADF or ENOTSOCK, the buffer, address
   and address_len untouched. */
#include <sys/socket.h>

ssize_t recvfrom(int socket, void *restrict buffer, size_t length, int flags,
                 struct sockaddr *restrict address, socklen_t *restrict address_len)
{
    (void)buffer;
    (void)length;
    (void)flags;
    (void)address;
    (void)address_len;
    return __yalibc_notsock(socket);
}
