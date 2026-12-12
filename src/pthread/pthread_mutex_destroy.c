/* pthread_mutex_destroy: destroys the mutex *mutex and answers 0 (POSIX.1-2024); a locked mutex is
   not destroyed and answers EBUSY. The object holds nothing to release and is left as it was. */
#include <errno.h>
#include <pthread.h>

int pthread_mutex_destroy(pthread_mutex_t *mutex)
{
    return mutex->__owner ? EBUSY : 0;
}
