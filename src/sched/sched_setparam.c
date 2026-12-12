/* sched_setparam: sets the scheduling parameters of the process pid to *param, and answers 0
   (POSIX.1-2024). A pid that is neither the process's id nor 0 names no process and answers -1 with
   errno ESRCH. The process runs under SCHED_OTHER, whose only priority is 0: that answers 0, and
   any other -1 with errno EINVAL. */
#include <sched.h>
#include <errno.h>
#include <unistd.h>

int sched_setparam(pid_t pid, const struct sched_param *param)
{
    if (pid != 0 && pid != getpid()) {
        errno = ESRCH;
        return -1;
    }
    if (param->sched_priority != 0) {
        errno = EINVAL;
        return -1;
    }
    return 0;
}
