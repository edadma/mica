/* posix_spawnattr_init: the default attributes (POSIX.1-2024): no flag, process group 0, an empty
   set of signals to default and an empty mask, policy 0 and scheduling parameters of zeros. It
   allocates nothing, so it never fails. */
#include <spawn.h>
#include <string.h>

int posix_spawnattr_init(posix_spawnattr_t *attr)
{
    memset(attr, 0, sizeof *attr);
    return 0;
}
