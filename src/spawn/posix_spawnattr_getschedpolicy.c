/* posix_spawnattr_getschedpolicy: the scheduling policy the object holds (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_getschedpolicy(const posix_spawnattr_t *restrict attr, int *restrict schedpolicy)
{
    *schedpolicy = attr->__policy;
    return 0;
}
