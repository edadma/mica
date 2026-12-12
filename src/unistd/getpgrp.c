/* getpgrp: the id of the process's group (POSIX.1-2024): the process's own, the leader of the one
   group there is. */
#include <unistd.h>

pid_t getpgrp(void)
{
    return getpid();
}
