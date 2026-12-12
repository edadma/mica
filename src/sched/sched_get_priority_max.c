/* sched_get_priority_max: the greatest priority of the policy policy (POSIX.1-2024): 0 for
   SCHED_OTHER, 32 for SCHED_FIFO and SCHED_RR; -1 with errno EINVAL for any other policy. */
#include <sched.h>
#include <errno.h>

int sched_get_priority_max(int policy)
{
    if (policy == SCHED_OTHER)
        return 0;
    if (policy == SCHED_FIFO || policy == SCHED_RR)
        return 32;
    errno = EINVAL;
    return -1;
}
