/* sched_rr_get_interval: stores in *interval the time a process runs under SCHED_RR before another
   takes its place, for the process pid, and answers 0 (POSIX.1-2024). Nothing takes the one
   process's place and there is no such time: *interval is 0 seconds. A pid that is neither the
   process's id nor 0 names no process and answers -1 with errno ESRCH, nothing stored. */
#include <sched.h>
#include <errno.h>
#include <unistd.h>

int sched_rr_get_interval(pid_t pid, struct timespec *interval)
{
    if (pid != 0 && pid != getpid()) {
        errno = ESRCH;
        return -1;
    }
    interval->tv_sec = 0;
    interval->tv_nsec = 0;
    return 0;
}
