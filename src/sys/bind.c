/* bind: give a socket its address (POSIX.1-2024 bind, docs/libc.md § Sockets). No descriptor is a
   socket here: -1 with errno EBADF or ENOTSOCK. */
#include <sys/socket.h>

int bind(int socket, const struct sockaddr *address, socklen_t address_len)
{
    (void)address;
    (void)address_len;
    return __yalibc_notsock(socket);
}
