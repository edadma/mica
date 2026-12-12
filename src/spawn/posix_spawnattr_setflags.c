/* posix_spawnattr_setflags: sets the flags, any OR of the seven POSIX_SPAWN_ flags (POSIX.1-2024).
   EINVAL for a value with any other bit, which leaves the object as it was. */
#include <spawn.h>
#include <errno.h>

int posix_spawnattr_setflags(posix_spawnattr_t *attr, short flags)
{
    if (flags & ~(POSIX_SPAWN_RESETIDS | POSIX_SPAWN_SETPGROUP | POSIX_SPAWN_SETSIGDEF | POSIX_SPAWN_SETSIGMASK |
            POSIX_SPAWN_SETSCHEDPARAM | POSIX_SPAWN_SETSCHEDULER | POSIX_SPAWN_SETSID))
        return EINVAL;
    attr->__flags = flags;
    return 0;
}
