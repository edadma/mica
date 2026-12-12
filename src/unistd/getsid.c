/* getsid: the id of the session leader's group for the process pid, or for this one for 0
   (POSIX.1-2024): the process's own id, the one session's leader; any other pid names no process, -1
   with ESRCH. */
#include <unistd.h>
#include <errno.h>

pid_t getsid(pid_t pid)
{
    pid_t self = getpid();

    if (pid != 0 && pid != self) {
        errno = ESRCH;
        return -1;
    }
    return self;
}
