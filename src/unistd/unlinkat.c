/* unlinkat: unlink by a directory descriptor, or with AT_REMOVEDIR rmdir by one (POSIX.1-2024 unlink,
   docs/libc.md § Paths). Answers unlink's answer, or rmdir's (ENOSYS until a port supplies rmdir), for
   AT_FDCWD or an absolute path; -1 with errno EINVAL for a flag with other bits, EBADF or ENOTDIR for
   a relative path at any other fd (__yalibc_atpath). */
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>

int __yalibc_atpath(int fd, const char *path);

int unlinkat(int fd, const char *path, int flag)
{
    if (flag & ~AT_REMOVEDIR) {
        errno = EINVAL;
        return -1;
    }
    if (__yalibc_atpath(fd, path) != 0)
        return -1;
    return flag ? rmdir(path) : unlink(path);
}
