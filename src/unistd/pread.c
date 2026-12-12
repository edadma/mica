/* pread: read, from offset and without moving the file offset (POSIX.1-2024 pread, docs/libc.md
   § Descriptors): the offset is noted, moved, and put back after the read. Answers what read does, or
   -1 with errno EINVAL for a negative offset, EBADF for an fd that is not open, ESPIPE for one that
   cannot seek, the console. */
#include <errno.h>
#include <unistd.h>

ssize_t pread(int fd, void *buf, size_t n, off_t offset)
{
    off_t at;
    ssize_t r;
    int e;

    if (offset < 0) {
        errno = EINVAL;
        return -1;
    }
    if ((at = lseek(fd, 0, SEEK_CUR)) < 0 || lseek(fd, offset, SEEK_SET) < 0)
        return -1;
    r = read(fd, buf, n);
    e = errno;
    lseek(fd, at, SEEK_SET);
    errno = e;
    return r;
}
