/* unlockpt: -1 with errno EINVAL, POSIX.1-2024's "the fildes argument is not associated with a
   master pseudo-terminal device": posix_openpt never opens one, so no descriptor is. */
#include <stdlib.h>
#include <errno.h>

int unlockpt(int fildes)
{
    (void)fildes;
    errno = EINVAL;
    return -1;
}
