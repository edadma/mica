/* open: the file at path opened through the _open stub with the access mode and flags of oflag
   (POSIX.1-2024 open, docs/libc.md § Descriptors); the mode a file it creates is born with, a third
   argument of type mode_t, is read only when oflag holds O_CREAT, and loses the bits of the file mode
   creation mask (umask). Answers the lowest free fd, or -1 with errno set by the stub — EEXIST,
   ENOENT, EINVAL for an access mode of 3, a flag that is none of fcntl.h's or O_TRUNC with O_RDONLY,
   EMFILE, the sandbox's refusals — or EINVAL here for a flag past the stubs' word.

   The flags the stub has no bit for are served here. O_CLOEXEC and O_CLOFORK ask for what is already
   so, there being no exec and no fork; O_NOCTTY the same, there being no controlling terminal;
   O_NONBLOCK, O_SYNC, O_DSYNC and O_RSYNC likewise, since the stub's read and write neither wait on
   another process nor hold bytes back; O_NOFOLLOW is accepted, the stubs having no way to tell a
   symbolic link. O_DIRECTORY fails: no descriptor here is a directory's, so a path that opens is
   ENOTDIR and is closed again, untouched, and any other keeps the stub's errno. */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include "__port.h"
#include "__fd.h"

int open(const char *path, int oflag, ...)
{
    va_list ap;
    mode_t mode = 0;

    if (oflag != (__YALIBC_SYS_INT)oflag) {
        errno = EINVAL;
        return -1;
    }
    if (oflag & O_DIRECTORY) {
        int fd = _open(path, O_RDONLY, 0);

        if (fd >= 0) {
            _close(fd);
            errno = ENOTDIR;
        }
        return -1;
    }
    if (oflag & O_CREAT) {
        va_start(ap, oflag);
        mode = va_arg(ap, mode_t) & ~__yalibc_umask;
        va_end(ap);
    }
    oflag &= ~(O_CLOEXEC | O_CLOFORK | O_NOCTTY | O_NOFOLLOW | O_NONBLOCK | O_SYNC | O_DSYNC | O_RSYNC);
    return _open(path, oflag, mode);
}
