/* setsockopt: set a socket option (POSIX.1-2024 setsockopt, docs/libc.md § Sockets). No descriptor is
   a socket here: -1 with errno EBADF or ENOTSOCK. */
#include <sys/socket.h>

int setsockopt(int socket, int level, int option_name, const void *option_value, socklen_t option_len)
{
    (void)level;
    (void)option_name;
    (void)option_value;
    (void)option_len;
    return __yalibc_notsock(socket);
}
