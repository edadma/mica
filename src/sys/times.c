/* times: stores the processor times of the process and of its children and answers the real time
   elapsed since a fixed moment, all in ticks of which sysconf(_SC_CLK_TCK) says there are 100 in a
   second (POSIX.1-2024). The process's time in the program is CLOCK_PROCESS_CPUTIME_ID's reading;
   nothing runs in a system for it and it has no children, so the other three are 0. The moment is
   the reset the process began at, so the answer is the same count, wrapping with clock_t. Where the
   target counts no cycles the four are 0 and the answer is (clock_t)-1 with ENOSYS. */
#include <sys/times.h>
#include <errno.h>
#include "__time.h"

clock_t times(struct tms *buffer)
{
    struct timespec t;
    clock_t ticks = 0;
    int bad = __yalibc_clock(CLOCK_PROCESS_CPUTIME_ID, &t) != 0;

    if (!bad)
        ticks = (clock_t)(t.tv_sec * 100 + t.tv_nsec / 10000000L);
    buffer->tms_utime = ticks;
    buffer->tms_stime = 0;
    buffer->tms_cutime = 0;
    buffer->tms_cstime = 0;
    if (bad) {
        errno = ENOSYS;
        return (clock_t)-1;
    }
    return ticks;
}
