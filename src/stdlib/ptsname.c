/* ptsname: a null pointer with errno ENOTTY (POSIX.1-2024): no descriptor is a master
   pseudo-terminal's, posix_openpt never opening one, so none has a slave to name. */
#include <stdlib.h>
#include <errno.h>

char *ptsname(int fildes)
{
    (void)fildes;
    errno = ENOTTY;
    return NULL;
}
