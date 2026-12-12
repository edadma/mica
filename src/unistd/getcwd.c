/* getcwd: would write the working directory's absolute path at buf, size bytes (POSIX.1-2024 getcwd,
   docs/libc.md § Paths). No stub tells the working directory: answers a null pointer with errno
   ENOSYS, buf untouched. realpath of a relative path fails through it. */
#include <unistd.h>
#include <errno.h>

char *getcwd(char *buf, size_t size)
{
    errno = ENOSYS;
    return (char *)0;
}
