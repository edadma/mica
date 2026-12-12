/* faccessat: access by a directory descriptor (POSIX.1-2024 access, docs/libc.md § Paths). AT_EACCESS
   asks for the effective IDs, which are the real ones here, so it changes nothing. Answers access's
   answer for AT_FDCWD or an absolute path; -1 with errno EINVAL for a flag with other bits, EBADF or
   ENOTDIR for a relative path at any other fd (__yalibc_atpath). */
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>

int __yalibc_atpath(int fd, const char *path);

int faccessat(int fd, const char *path, int amode, int flag)
{
    if (flag & ~AT_EACCESS) {
        errno = EINVAL;
        return -1;
    }
    if (__yalibc_atpath(fd, path) != 0)
        return -1;
    return access(path, amode);
}
