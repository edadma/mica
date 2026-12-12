/* getuid: the process's real user id (POSIX.1-2024): 0, the one user. */
#include <unistd.h>

uid_t getuid(void)
{
    return 0;
}
