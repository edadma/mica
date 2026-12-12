/* readlinkat: readlink by a directory descriptor (POSIX.1-2024 readlink, docs/libc.md § Paths).
   Answers readlink's answer for AT_FDCWD or an absolute path; -1 with errno EBADF or ENOTDIR for a
   relative path at any other fd (__yalibc_atpath). */
#include <unistd.h>

int __yalibc_atpath(int fd, const char *path);

ssize_t readlinkat(int fd, const char *restrict path, char *restrict buf, size_t bufsize)
{
    if (__yalibc_atpath(fd, path) != 0)
        return -1;
    return readlink(path, buf, bufsize);
}
