/* setpgid: puts the process pid, or this one for 0, in the group pgid, or in one of its own id for 0
   (POSIX.1-2024). The process is already the leader of the group of its own id, so naming it and
   that group changes nothing and answers 0. A negative pgid is EINVAL; any other pid names no
   process, ESRCH; any other group is one no process of the session is in, EPERM. */
#include <unistd.h>
#include <errno.h>

int setpgid(pid_t pid, pid_t pgid)
{
    pid_t self = getpid();
    int e = 0;

    if (pgid < 0)
        e = EINVAL;
    else if (pid != 0 && pid != self)
        e = ESRCH;
    else if (pgid != 0 && pgid != self)
        e = EPERM;
    if (e) {
        errno = e;
        return -1;
    }
    return 0;
}
