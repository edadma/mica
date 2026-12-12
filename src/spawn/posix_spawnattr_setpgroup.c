/* posix_spawnattr_setpgroup: sets the process group, any pid_t; whether it names a group is for
   posix_spawn to say (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_setpgroup(posix_spawnattr_t *attr, pid_t pgroup)
{
    attr->__pgroup = pgroup;
    return 0;
}
