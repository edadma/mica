/* posix_spawnattr_destroy: nothing to free; the object may be initialised again (POSIX.1-2024). */
#include <spawn.h>

int posix_spawnattr_destroy(posix_spawnattr_t *attr)
{
    (void)attr;
    return 0;
}
