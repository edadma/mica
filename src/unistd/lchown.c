/* lchown: chown of a symbolic link itself (POSIX.1-2024 lchown, docs/libc.md § Paths). No stub sets
   an owner or group: answers -1 with errno ENOSYS. */
#include <unistd.h>
#include <errno.h>

int lchown(const char *path, uid_t owner, gid_t group)
{
    errno = ENOSYS;
    return -1;
}
