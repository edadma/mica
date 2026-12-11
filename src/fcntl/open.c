/* open: the file at path opened through the _open stub with the access mode and flags of oflag
   (POSIX.1-2024 open, docs/libc.md § Descriptors); the mode a file it creates is born with, a third
   argument of type mode_t, is read only when oflag holds O_CREAT. Answers the lowest free fd, or -1
   with errno set by the stub — EEXIST, ENOENT, EINVAL for an access mode of 3, a flag it has no bit
   for or O_TRUNC with O_RDONLY, EMFILE, the sandbox's refusals — or EINVAL here for a flag past the
   stubs' word. */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include "__port.h"

int open(const char *path, int oflag, ...)
{
    va_list ap;
    mode_t mode = 0;

    if (oflag != (__YALIBC_SYS_INT)oflag) {
        errno = EINVAL;
        return -1;
    }
    if (oflag & O_CREAT) {
        va_start(ap, oflag);
        mode = va_arg(ap, mode_t);
        va_end(ap);
    }
    return _open(path, oflag, mode);
}
