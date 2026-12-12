/* posix_spawnattr_setsigmask: sets the signal mask (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_setsigmask(posix_spawnattr_t *restrict attr, const sigset_t *restrict sigmask)
{
    attr->__sigmask = *sigmask;
    return 0;
}
