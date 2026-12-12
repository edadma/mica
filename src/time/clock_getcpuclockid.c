/* clock_getcpuclockid: the processor-time clock of the process pid, into *clock_id (POSIX.1-2024
   clock_getcpuclockid, docs/libc.md § Time zone, getdate and timers). The one process, named by its
   id or by 0, has CLOCK_PROCESS_CPUTIME_ID and the answer is 0; any other pid names no process and
   the answer is ESRCH, *clock_id untouched. errno is not set. */
#include <errno.h>
#include <time.h>
#include <unistd.h>

int clock_getcpuclockid(pid_t pid, clockid_t *clock_id)
{
    if (pid != 0 && pid != getpid())
        return ESRCH;
    *clock_id = CLOCK_PROCESS_CPUTIME_ID;
    return 0;
}
