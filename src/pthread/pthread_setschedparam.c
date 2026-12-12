/* pthread_setschedparam: sets the scheduling policy and parameters of the thread thread to policy
   and *param (POSIX.1-2024). An id other than the one thread's is no thread's, ESRCH. A policy that
   is none of SCHED_OTHER, SCHED_FIFO and SCHED_RR, or a priority that is not one of the policy's (0
   for SCHED_OTHER, 1 to 32 for the other two), answers EINVAL. SCHED_OTHER at priority 0 is what
   the thread runs under, and answers 0; there is no scheduler to run it under SCHED_FIFO or
   SCHED_RR, which answer ENOTSUP. Nothing changes. */
#include <errno.h>
#include "__pthread.h"

int pthread_setschedparam(pthread_t thread, int policy, const struct sched_param *param)
{
    int p = param->sched_priority;

    if (thread != __YALIBC_THREAD)
        return ESRCH;
    if (policy == SCHED_OTHER)
        return p == 0 ? 0 : EINVAL;
    if (policy != SCHED_FIFO && policy != SCHED_RR)
        return EINVAL;
    return p < __YALIBC_PRIO_MIN || p > __YALIBC_PRIO_MAX ? EINVAL : ENOTSUP;
}
