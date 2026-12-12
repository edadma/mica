/* getrusage: stores the resources the process (RUSAGE_SELF) or its ended children
   (RUSAGE_CHILDREN) have used and answers 0 (POSIX.1-2024). The process's time in the program is its
   processor time, CLOCK_PROCESS_CPUTIME_ID's reading cut to the microsecond, or 0 where the target
   counts no cycles; nothing runs in a system for it, and it has no children: every other time is 0.
   A who that is neither is -1 with EINVAL. */
#include <sys/resource.h>
#include <errno.h>
#include "__time.h"

int getrusage(int who, struct rusage *r_usage)
{
    struct timespec t;

    if (who != RUSAGE_SELF && who != RUSAGE_CHILDREN) {
        errno = EINVAL;
        return -1;
    }
    if (who != RUSAGE_SELF || __yalibc_clock(CLOCK_PROCESS_CPUTIME_ID, &t) != 0) {
        t.tv_sec = 0;
        t.tv_nsec = 0;
    }
    r_usage->ru_utime.tv_sec = t.tv_sec;
    r_usage->ru_utime.tv_usec = t.tv_nsec / 1000;
    r_usage->ru_stime.tv_sec = 0;
    r_usage->ru_stime.tv_usec = 0;
    return 0;
}
