/* fork: makes a second process, a copy of this one (POSIX.1-2024). There is one process and nothing
   to hold another: -1 with EAGAIN, "the system lacked the necessary resources to create another
   process", and no fork handler runs. */
#include <unistd.h>
#include <errno.h>

pid_t fork(void)
{
    errno = EAGAIN;
    return -1;
}
