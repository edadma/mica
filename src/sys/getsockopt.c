/* getsockopt: read a socket option (POSIX.1-2024 getsockopt, docs/libc.md § Sockets). No descriptor
   is a socket here: -1 with errno EBADF or ENOTSOCK, option_value and option_len untouched. */
#include <sys/socket.h>

int getsockopt(int socket, int level, int option_name, void *restrict option_value,
               socklen_t *restrict option_len)
{
    (void)level;
    (void)option_name;
    (void)option_value;
    (void)option_len;
    return __yalibc_notsock(socket);
}
