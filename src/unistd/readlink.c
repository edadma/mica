/* readlink: would write the contents of the symbolic link at path at buf (POSIX.1-2024 readlink,
   docs/libc.md § Paths). No file here is a symbolic link, so it always answers -1: with errno EINVAL
   for a file or a directory that is there ("the path argument names a file that is not a symbolic
   link"), otherwise with lstat's error (ENOENT for a missing file or an empty path, the sandbox's
   refusals). buf is untouched. */
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>

ssize_t readlink(const char *restrict path, char *restrict buf, size_t bufsize)
{
    struct stat st;

    if (lstat(path, &st) == 0 || errno == EISDIR)
        errno = EINVAL;
    return -1;
}
