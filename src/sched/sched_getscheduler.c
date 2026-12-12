/* sched_getscheduler: the scheduling policy of the process pid (POSIX.1-2024). The one process,
   named by its id or by 0, runs under SCHED_OTHER; any other pid names no process and answers -1
   with errno ESRCH. */
#include <sched.h>
#include <errno.h>
#include <unistd.h>

int sched_getscheduler(pid_t pid)
{
    if (pid != 0 && pid != getpid()) {
        errno = ESRCH;
        return -1;
    }
    return SCHED_OTHER;
}
