/* rmdir: would remove the empty directory at path (POSIX.1-2024 rmdir, docs/libc.md § Paths). No
   stub removes a directory: answers -1 with errno ENOSYS. unlinkat with AT_REMOVEDIR answers through
   it. */
#include <unistd.h>
#include <errno.h>

int rmdir(const char *path)
{
    errno = ENOSYS;
    return -1;
}
