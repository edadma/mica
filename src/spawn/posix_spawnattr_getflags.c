/* posix_spawnattr_getflags: the flags the object holds (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_getflags(const posix_spawnattr_t *restrict attr, short *restrict flags)
{
    *flags = attr->__flags;
    return 0;
}
