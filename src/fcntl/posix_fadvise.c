/* posix_fadvise: advice on how the len bytes at offset of the file open at fd will be used
   (POSIX.1-2024 posix_fadvise, docs/libc.md § Descriptors). The advice changes nothing. Answers 0, or
   an error number, errno left alone: EINVAL for advice that is none of the six or a negative len,
   EBADF for an fd that is not open, ESPIPE for one that cannot seek, the console. */
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int posix_fadvise(int fd, off_t offset, off_t len, int advice)
{
    int e = errno, r = 0;

    (void)offset;
    if (len < 0 || advice < POSIX_FADV_NORMAL || advice > POSIX_FADV_NOREUSE)
        return EINVAL;
    if (lseek(fd, 0, SEEK_CUR) < 0)
        r = errno;
    errno = e;
    return r;
}
