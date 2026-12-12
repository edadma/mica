/* unlockpt: -1 with errno set (POSIX.1-2024): EBADF for a fildes that is not open, and for any open
   descriptor EINVAL, "the fildes argument is not associated with a master pseudo-terminal device" —
   posix_openpt never opens one, so no descriptor is. */
#include <stdlib.h>
#include <errno.h>
#include "__fd.h"

int unlockpt(int fildes)
{
    if (__yalibc_fd_open(fildes) == 0)
        errno = EINVAL;
    return -1;
}
