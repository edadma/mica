/* posix_spawnattr_getsigmask: the signal mask the object holds (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_getsigmask(const posix_spawnattr_t *restrict attr, sigset_t *restrict sigmask)
{
    *sigmask = attr->__sigmask;
    return 0;
}
