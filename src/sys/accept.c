/* accept: take a connection from a listening socket (POSIX.1-2024 accept, docs/libc.md § Sockets). No
   descriptor is a socket here: -1 with errno EBADF or ENOTSOCK, address and address_len untouched. */
#include <sys/socket.h>

int accept(int socket, struct sockaddr *restrict address, socklen_t *restrict address_len)
{
    (void)address;
    (void)address_len;
    return __yalibc_notsock(socket);
}
