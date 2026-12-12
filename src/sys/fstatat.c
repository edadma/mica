/* fstatat: stat by a directory descriptor, or with AT_SYMLINK_NOFOLLOW lstat by one (POSIX.1-2024
   fstatat, docs/libc.md § Paths). Answers stat's or lstat's answer for AT_FDCWD or an absolute path;
   -1 with errno EINVAL for a flag with other bits, EBADF or ENOTDIR for a relative path at any other
   fd (__yalibc_atpath). */
#include <sys/stat.h>
#include <errno.h>
#include <fcntl.h>

int __yalibc_atpath(int fd, const char *path);

int fstatat(int fd, const char *restrict path, struct stat *restrict buf, int flag)
{
    if (flag & ~AT_SYMLINK_NOFOLLOW) {
        errno = EINVAL;
        return -1;
    }
    if (__yalibc_atpath(fd, path) != 0)
        return -1;
    return flag ? lstat(path, buf) : stat(path, buf);
}
