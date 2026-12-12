/* posix_fallocate: room made for the len bytes at offset of the file open at fd (POSIX.1-2024
   posix_fallocate, docs/libc.md § Descriptors). A file that ends before offset + len is lengthened to
   it with zero bytes, written at its end; one that reaches it is left as it is. The file offset is
   where it was afterwards. Answers 0, or an error number, errno left alone: EINVAL for a negative
   offset or a len not above zero, EFBIG where offset + len is past an off_t, EBADF for an fd that is
   not open or not open for writing, ESPIPE for one that cannot seek, or what a failed write said. */
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int posix_fallocate(int fd, off_t offset, off_t len)
{
    static const char zeros[16];
    int e = errno, r = 0;
    off_t at, end, need;

    if (offset < 0 || len <= 0)
        return EINVAL;
    if (len > (off_t)(~(unsigned long)0 >> 1) - offset)
        return EFBIG;
    need = offset + len;
    if ((at = lseek(fd, 0, SEEK_CUR)) < 0 || write(fd, zeros, 0) < 0 || (end = lseek(fd, 0, SEEK_END)) < 0)
        r = errno;
    else {
        while (end < need) {
            ssize_t n = write(fd, zeros, need - end < 16 ? (size_t)(need - end) : 16);

            if (n <= 0) {
                r = n ? errno : ENOSPC;
                break;
            }
            end += n;
        }
        lseek(fd, at, SEEK_SET);
    }
    errno = e;
    return r;
}
