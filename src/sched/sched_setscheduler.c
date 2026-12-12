/* sched_setscheduler: sets the scheduling policy and parameters of the process pid to policy and
   *param, and answers the policy it had (POSIX.1-2024). A pid that is neither the process's id nor
   0 names no process: -1 with errno ESRCH. A policy that is none of SCHED_OTHER, SCHED_FIFO and
   SCHED_RR, or a priority that is not one of the policy's (0 for SCHED_OTHER, 1 to 32 for the other
   two), answers -1 with errno EINVAL. SCHED_OTHER at priority 0 is what the process runs under, and
   answers SCHED_OTHER; there is no scheduler to run it under SCHED_FIFO or SCHED_RR, which answer
   -1 with errno EPERM. Nothing changes. */
#include <sched.h>
#include <errno.h>
#include <unistd.h>

int sched_setscheduler(pid_t pid, int policy, const struct sched_param *param)
{
    int p = param->sched_priority;

    if (pid != 0 && pid != getpid())
        errno = ESRCH;
    else if (policy == SCHED_OTHER ? p != 0
        : (policy != SCHED_FIFO && policy != SCHED_RR) || p < 1 || p > 32)
        errno = EINVAL;
    else if (policy != SCHED_OTHER)
        errno = EPERM;
    else
        return SCHED_OTHER;
    return -1;
}
