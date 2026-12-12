/* __yalibc_atpath: whether path, taken relative to the directory open at fd, is one the function
   without a descriptor can be given as it stands — the rule faccessat, fstatat, readlinkat, renameat
   and unlinkat share (docs/libc.md § Paths). Answers 0 where fd is AT_FDCWD or path is absolute.
   Otherwise the path would start at fd's directory, and no descriptor here is one: answers -1 with
   errno EBADF for an fd that is not open (fstat's answer), ENOTDIR for one that is. */
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>

int __yalibc_atpath(int fd, const char *path)
{
    struct stat st;

    if (fd == AT_FDCWD || path[0] == '/')
        return 0;
    if (fstat(fd, &st) == 0)
        errno = ENOTDIR;
    return -1;
}
