/* pthread_cond_signal: unblocks a thread waiting on *cond and answers 0 (POSIX.1-2024); none can be
   waiting, which POSIX gives no effect. */
#include <pthread.h>

int pthread_cond_signal(pthread_cond_t *cond)
{
    (void)cond;
    return 0;
}
