/* getegid: the process's effective group id (POSIX.1-2024): 0, the one group. */
#include <unistd.h>

gid_t getegid(void)
{
    return 0;
}
