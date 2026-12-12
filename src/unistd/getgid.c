/* getgid: the process's real group id (POSIX.1-2024): 0, the one group. */
#include <unistd.h>

gid_t getgid(void)
{
    return 0;
}
