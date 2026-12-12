/* accept4: accept, with flags for the new descriptor (POSIX.1-2024 accept4, docs/libc.md § Sockets).
   No descriptor is a socket here: -1 with errno EBADF or ENOTSOCK, address and address_len untouched. */
#include <sys/socket.h>

int accept4(int socket, struct sockaddr *restrict address, socklen_t *restrict address_len, int flag)
{
    (void)address;
    (void)address_len;
    (void)flag;
    return __yalibc_notsock(socket);
}
