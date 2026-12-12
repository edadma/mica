/* link: would give the file at path1 the further name path2 (POSIX.1-2024 link, docs/libc.md
   § Paths). No stub makes a link: answers -1 with errno ENOSYS. */
#include <unistd.h>
#include <errno.h>

int link(const char *path1, const char *path2)
{
    errno = ENOSYS;
    return -1;
}
