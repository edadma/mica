/* ptsname_r: never names a device, posix_openpt never opening a master pseudo-terminal (POSIX.1-2024;
   the error is its return value, errno and the buffer are left alone). It answers EBADF for a fildes
   that is not open, then EINVAL for a null name, and ENOTTY for any open descriptor, none being a
   master pseudo-terminal's. */
#include <stdlib.h>
#include <errno.h>
#include "__fd.h"

int ptsname_r(int fildes, char *name, size_t namesize)
{
    int e = errno, r;

    (void)namesize;
    r = __yalibc_fd_open(fildes) ? EBADF : name == NULL ? EINVAL : ENOTTY;
    errno = e;
    return r;
}
