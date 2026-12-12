/* ptsname_r: answers ENOTTY and leaves the buffer alone (POSIX.1-2024; the error is its return
   value, errno is not set): no descriptor is a master pseudo-terminal's, posix_openpt never
   opening one. */
#include <stdlib.h>
#include <errno.h>

int ptsname_r(int fildes, char *name, size_t namesize)
{
    (void)fildes;
    (void)name;
    (void)namesize;
    return ENOTTY;
}
