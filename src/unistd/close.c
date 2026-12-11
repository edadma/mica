/* close: the fd closed through the _close stub, its number free for open again (POSIX.1-2024 close,
   docs/libc.md § Descriptors). Answers 0, or -1 with errno EBADF for an fd that is not open, one past
   the stubs' word among them. A stream over the fd is not told: fclose is how a stream's fd is
   closed. */
#include <errno.h>
#include <unistd.h>
#include "__port.h"

int close(int fd)
{
    if (fd != (__YALIBC_SYS_INT)fd) {
        errno = EBADF;
        return -1;
    }
    return _close(fd);
}
