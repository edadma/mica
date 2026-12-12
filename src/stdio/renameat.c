/* renameat: rename by directory descriptors (POSIX.1-2024 rename, docs/libc.md § Paths). Answers
   rename's answer where each path is absolute or its fd AT_FDCWD; -1 with errno EBADF or ENOTDIR for
   a relative path at any other fd (__yalibc_atpath), old's told first. */
#include <stdio.h>

int __yalibc_atpath(int fd, const char *path);

int renameat(int oldfd, const char *old, int newfd, const char *new)
{
    if (__yalibc_atpath(oldfd, old) != 0 || __yalibc_atpath(newfd, new) != 0)
        return -1;
    return rename(old, new);
}
