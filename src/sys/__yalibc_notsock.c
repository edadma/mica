/* __yalibc_notsock: the answer of every function that takes a socket, in a library with no sockets
   (docs/libc.md § Sockets): -1, with errno EBADF where fd is not an open descriptor (isatty's own
   answer for it) and ENOTSOCK where it is, a file or a terminal being no socket. */
#include <errno.h>
#include <sys/socket.h>
#include <unistd.h>

int __yalibc_notsock(int fd)
{
    if (isatty(fd) || errno != EBADF)
        errno = ENOTSOCK;
    return -1;
}
