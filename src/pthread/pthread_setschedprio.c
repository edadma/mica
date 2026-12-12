/* pthread_setschedprio: sets the scheduling priority of the thread thread to prio (POSIX.1-2024). An
   id other than the one thread's is no thread's, ESRCH. The thread runs under SCHED_OTHER, whose
   only priority is 0: that answers 0, and any other EINVAL. */
#include <errno.h>
#include "__pthread.h"

int pthread_setschedprio(pthread_t thread, int prio)
{
    if (thread != __YALIBC_THREAD)
        return ESRCH;
    return prio == 0 ? 0 : EINVAL;
}
