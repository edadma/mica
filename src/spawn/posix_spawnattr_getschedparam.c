/* posix_spawnattr_getschedparam: the scheduling parameters the object holds (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_getschedparam(const posix_spawnattr_t *restrict attr, struct sched_param *restrict schedparam)
{
    *schedparam = attr->__param;
    return 0;
}
