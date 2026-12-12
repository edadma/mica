/* pthread_mutex_consistent: marks the robust mutex *mutex, left inconsistent by an owner that ended
   holding it, consistent again (POSIX.1-2024). A mutex's owner ends only with the program, so no
   mutex is ever inconsistent and the answer is EINVAL. */
#include <errno.h>
#include <pthread.h>

int pthread_mutex_consistent(pthread_mutex_t *mutex)
{
    (void)mutex;
    return EINVAL;
}
