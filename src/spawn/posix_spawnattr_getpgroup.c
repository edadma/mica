/* posix_spawnattr_getpgroup: the process group the object holds (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_getpgroup(const posix_spawnattr_t *restrict attr, pid_t *restrict pgroup)
{
    *pgroup = attr->__pgroup;
    return 0;
}
