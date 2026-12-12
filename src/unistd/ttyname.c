/* ttyname: the path of the terminal fildes is (POSIX.1-2024 ttyname, docs/libc.md § Terminals). No
   path names a terminal, so it answers a null pointer each time, errno EBADF for an fd that is not
   open, ENOTTY for one that is no terminal and ENOSYS for a terminal. */
#include <errno.h>
#include <unistd.h>

char *ttyname(int fildes)
{
    if (isatty(fildes))
        errno = ENOSYS;
    return 0;
}
