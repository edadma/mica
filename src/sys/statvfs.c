/* statvfs: would write at buf the status of the file system holding path (POSIX.1-2024 fstatvfs,
   docs/libc.md § Paths). No stub tells anything of a file system: answers -1 with errno ENOSYS, *buf
   untouched. */
#include <sys/statvfs.h>
#include <errno.h>

int statvfs(const char *restrict path, struct statvfs *restrict buf)
{
    errno = ENOSYS;
    return -1;
}
