/* posix_spawnattr_setschedpolicy: sets the scheduling policy; whether it is one is for posix_spawn
   to say (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_setschedpolicy(posix_spawnattr_t *attr, int schedpolicy)
{
    attr->__policy = schedpolicy;
    return 0;
}
