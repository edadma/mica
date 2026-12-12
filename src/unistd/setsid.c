/* setsid: makes a session with the process its leader (POSIX.1-2024). The process is a process
   group's leader already, which the call does not allow: -1 with EPERM. */
#include <unistd.h>
#include <errno.h>

pid_t setsid(void)
{
    errno = EPERM;
    return -1;
}
