/* sched_getparam: stores in *param the scheduling parameters of the process pid, and answers 0
   (POSIX.1-2024). The one process, named by its id or by 0, runs at priority 0; any other pid names
   no process and answers -1 with errno ESRCH, nothing stored. */
#include <sched.h>
#include <errno.h>
#include <unistd.h>

int sched_getparam(pid_t pid, struct sched_param *param)
{
    if (pid != 0 && pid != getpid()) {
        errno = ESRCH;
        return -1;
    }
    param->sched_priority = 0;
    return 0;
}
