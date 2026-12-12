/* geteuid: the process's effective user id (POSIX.1-2024): 0, the one user. */
#include <unistd.h>

uid_t geteuid(void)
{
    return 0;
}
