/* getresuid: stores the process's real, effective and saved user ids (POSIX.1-2024): 0 each, and
   answers 0. */
#include <unistd.h>

int getresuid(uid_t *restrict ruid, uid_t *restrict euid, uid_t *restrict suid)
{
    *ruid = 0;
    *euid = 0;
    *suid = 0;
    return 0;
}
