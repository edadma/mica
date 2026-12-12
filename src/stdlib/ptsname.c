/* ptsname: a null pointer with errno set (POSIX.1-2024): EBADF for a fildes that is not open, and
   ENOTTY for any open descriptor — none is a master pseudo-terminal's, posix_openpt never opening
   one, so none has a slave to name. */
#include <stdlib.h>
#include <errno.h>
#include "__fd.h"

char *ptsname(int fildes)
{
    if (__yalibc_fd_open(fildes) == 0)
        errno = ENOTTY;
    return NULL;
}
