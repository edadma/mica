/* mkdtemp: would make a directory under a name written over template's XXXXXX (POSIX.1-2024 mkdtemp,
   docs/libc.md § Paths). No stub makes a directory: answers a null pointer with errno ENOSYS, template
   untouched. */
#include <stdlib.h>
#include <errno.h>

char *mkdtemp(char *template)
{
    errno = ENOSYS;
    return NULL;
}
