/* pthread_cond_wait: would unlock *mutex and wait until *cond is signalled (POSIX.1-2024). A mutex
   the thread does not hold answers EPERM. Otherwise only another thread could signal *cond and
   there is none, so the wait would never end: it answers EDEADLK at once, *mutex held as it was, as
   pthread_mutex_lock answers a lock that cannot come and cnd_wait answers thrd_error. */
#include <errno.h>
#include "__pthread.h"

int pthread_cond_wait(pthread_cond_t *restrict cond, pthread_mutex_t *restrict mutex)
{
    (void)cond;
    return mutex->__owner == __YALIBC_THREAD ? EDEADLK : EPERM;
}
