/* access: whether the file at path is there (F_OK) and may be read, written or executed (R_OK, W_OK,
   X_OK, ORed) (POSIX.1-2024 access, docs/libc.md § Paths): the file opened through the _open stub —
   for writing where W_OK is asked, without O_CREAT or O_TRUNC so nothing is made or emptied — and
   closed. Answers 0, or -1 with errno set: EINVAL for an amode with other bits, the open's error
   (ENOENT for a missing file or an empty path, EACCES where the sandbox refuses), EACCES for X_OK of
   a file, none being executable here. A directory, which the stub answers EISDIR, is there and can be
   read and searched: 0 for F_OK, R_OK and X_OK, errno as it was; whether it can be written is not
   told, and W_OK of it stays -1 with EISDIR. */
#include <unistd.h>
#include <errno.h>
#include "__port.h"

int access(const char *path, int amode)
{
    int e = errno, fd;

    if (amode & ~(R_OK | W_OK | X_OK)) {
        errno = EINVAL;
        return -1;
    }
    fd = _open(path, amode & W_OK ? (amode & R_OK ? O_RDWR : O_WRONLY) : O_RDONLY, 0);
    if (fd == -1) {
        if (errno != EISDIR || amode & W_OK)
            return -1;
        errno = e;
        return 0;
    }
    if (_close(fd) == -1)
        return -1;
    if (amode & X_OK) {
        errno = EACCES;
        return -1;
    }
    return 0;
}
