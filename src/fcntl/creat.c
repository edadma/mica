/* creat: open(path, O_WRONLY | O_CREAT | O_TRUNC, mode) through the _open stub (POSIX.1-2024 creat,
   docs/libc.md § Descriptors): the file made, or emptied where it is there, and opened for writing,
   its mode less the bits of the file mode creation mask (umask). Answers the fd, or -1 with errno set
   by the stub. */
#include <fcntl.h>
#include "__port.h"
#include "__fd.h"

int creat(const char *path, mode_t mode)
{
    return _open(path, O_WRONLY | O_CREAT | O_TRUNC, mode & ~__yalibc_umask);
}
