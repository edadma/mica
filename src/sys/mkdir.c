/* mkdir: would make a directory at path (POSIX.1-2024 mkdir, docs/libc.md § Paths). No stub makes
   one: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int mkdir(const char *path, mode_t mode)
{
    errno = ENOSYS;
    return -1;
}
