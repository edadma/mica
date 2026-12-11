/* lseek: the file offset of fd moved to offset from the start (SEEK_SET), the offset now (SEEK_CUR)
   or the end (SEEK_END), through the _lseek stub (POSIX.1-2024 lseek, docs/libc.md § Descriptors).
   Answers the new offset, or -1 with errno set and the offset unmoved: EBADF for an fd that is not
   open, EINVAL for another whence or a position before the start, ESPIPE for the console; an fd or a
   whence past the stubs' word is EBADF or EINVAL here. A position past the end is allowed, and a
   write there leaves zeroes between. */
#include <errno.h>
#include <unistd.h>
#include "__port.h"

off_t lseek(int fd, off_t offset, int whence)
{
    if (fd != (__YALIBC_SYS_INT)fd) {
        errno = EBADF;
        return -1;
    }
    if (whence != (__YALIBC_SYS_INT)whence) {
        errno = EINVAL;
        return -1;
    }
    return _lseek(fd, offset, whence);
}
