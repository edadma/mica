/* pthread_getcpuclockid: stores in *clock_id the processor-time clock of the thread thread_id, and
   answers 0 (POSIX.1-2024). The one thread's processor time is all of the process's, so its clock
   is CLOCK_PROCESS_CPUTIME_ID, which the clock functions read; any other id is no thread's, ESRCH,
   nothing stored. */
#include <errno.h>
#include "__pthread.h"

int pthread_getcpuclockid(pthread_t thread_id, clockid_t *clock_id)
{
    if (thread_id != __YALIBC_THREAD)
        return ESRCH;
    *clock_id = CLOCK_PROCESS_CPUTIME_ID;
    return 0;
}
