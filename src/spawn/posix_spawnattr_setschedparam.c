/* posix_spawnattr_setschedparam: sets the scheduling parameters; whether a policy takes them is for
   posix_spawn to say (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_setschedparam(posix_spawnattr_t *restrict attr, const struct sched_param *restrict schedparam)
{
    attr->__param = *schedparam;
    return 0;
}
