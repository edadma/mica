/* stat: the status of the file at path (POSIX.1-2024 stat, docs/libc.md § File status): the file
   opened for reading through the _open stub, its status fstat's, then closed through _close. Answers
   0 with *buf written, or -1 with errno from whichever failed: the open's (ENOENT for a missing file or
   an empty path, EISDIR for a directory, which the stub will not open, the sandbox's refusals), then
   fstat's, then the close's. A file that cannot be opened for reading has no status here. */
#include <errno.h>
#include <sys/stat.h>
#include "__port.h"

int stat(const char *restrict path, struct stat *restrict buf)
{
    int fd = _open(path, O_RDONLY, 0), r, e;

    if (fd == -1)
        return -1;
    r = fstat(fd, buf);
    e = errno;
    if (_close(fd) == -1 && r == 0)
        return -1;
    errno = e;
    return r;
}
