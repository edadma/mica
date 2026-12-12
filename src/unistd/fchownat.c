/* fchownat: chown by a directory descriptor (POSIX.1-2024 chown, docs/libc.md § Paths). No stub sets
   an owner or group: answers -1 with errno ENOSYS. */
#include <unistd.h>
#include <errno.h>

int fchownat(int fd, const char *path, uid_t owner, gid_t group, int flag)
{
    errno = ENOSYS;
    return -1;
}
