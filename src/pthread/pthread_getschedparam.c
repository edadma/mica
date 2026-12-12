/* pthread_getschedparam: stores in *policy and *param the scheduling policy and parameters of the
   thread thread, and answers 0 (POSIX.1-2024). The one thread runs under SCHED_OTHER at priority 0;
   any other id is no thread's, ESRCH, nothing stored. */
#include <errno.h>
#include "__pthread.h"

int pthread_getschedparam(pthread_t thread, int *restrict policy, struct sched_param *restrict param)
{
    if (thread != __YALIBC_THREAD)
        return ESRCH;
    *policy = SCHED_OTHER;
    param->sched_priority = 0;
    return 0;
}
