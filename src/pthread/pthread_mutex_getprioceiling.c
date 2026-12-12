/* pthread_mutex_getprioceiling: stores *mutex's priority ceiling in *prioceiling and answers 0
   (POSIX.1-2024); a mutex whose protocol is PTHREAD_PRIO_NONE has none to give and answers EINVAL,
   nothing stored. */
#include <errno.h>
#include <pthread.h>

int pthread_mutex_getprioceiling(const pthread_mutex_t *restrict mutex, int *restrict prioceiling)
{
    if (mutex->__protocol == PTHREAD_PRIO_NONE)
        return EINVAL;
    *prioceiling = mutex->__ceiling;
    return 0;
}
