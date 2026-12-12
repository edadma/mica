/* symlink: would make path2 a symbolic link holding path1 (POSIX.1-2024 symlink, docs/libc.md
   § Paths). No stub makes one: answers -1 with errno ENOSYS. */
#include <unistd.h>
#include <errno.h>

int symlink(const char *path1, const char *path2)
{
    errno = ENOSYS;
    return -1;
}
