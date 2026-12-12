/* setpgid: puts the process pid, or this one for 0, in the group pgid, or in one of its own id for 0
   (POSIX.1-2024). A negative pgid is EINVAL; a pid that is neither 0 nor the process's own names no
   process, ESRCH. The process itself is the leader of its session, and POSIX has setpgid fail for a
   session leader whatever the group, its own too: EPERM. So no call succeeds. */
#include <unistd.h>
#include <errno.h>

int setpgid(pid_t pid, pid_t pgid)
{
    if (pgid < 0)
        errno = EINVAL;
    else if (pid != 0 && pid != getpid())
        errno = ESRCH;
    else
        errno = EPERM;
    return -1;
}
