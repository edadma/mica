/* chown: would set the owner and group of the file at path (POSIX.1-2024 chown, docs/libc.md
   § Paths). No stub sets them: answers -1 with errno ENOSYS. */
#include <unistd.h>
#include <errno.h>

int chown(const char *path, uid_t owner, gid_t group)
{
    errno = ENOSYS;
    return -1;
}
