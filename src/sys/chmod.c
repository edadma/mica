/* chmod: would set the mode of the file at path (POSIX.1-2024 chmod, docs/libc.md § Paths). No stub
   changes a mode: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int chmod(const char *path, mode_t mode)
{
    errno = ENOSYS;
    return -1;
}
