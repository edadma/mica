/* pthread_cond_broadcast: unblocks every thread waiting on *cond and answers 0 (POSIX.1-2024); none
   can be waiting, which POSIX gives no effect. */
#include <pthread.h>

int pthread_cond_broadcast(pthread_cond_t *cond)
{
    (void)cond;
    return 0;
}
