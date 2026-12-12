/* getresgid: stores the process's real, effective and saved group ids (POSIX.1-2024): 0 each, and
   answers 0. */
#include <unistd.h>

int getresgid(gid_t *restrict rgid, gid_t *restrict egid, gid_t *restrict sgid)
{
    *rgid = 0;
    *egid = 0;
    *sgid = 0;
    return 0;
}
