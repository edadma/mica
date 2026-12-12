/* pthread_mutex_lock: locks *mutex (POSIX.1-2024). An unlocked mutex, or a recursive one the thread
   holds, is locked as pthread_mutex_trylock locks it. A mutex the thread holds and cannot lock again
   could only be unlocked by the thread itself, which would be waiting: it answers EDEADLK, still
   held once. POSIX requires that of type PTHREAD_MUTEX_ERRORCHECK and allows it of any mutex whose
   deadlock is detected, so PTHREAD_MUTEX_NORMAL and PTHREAD_MUTEX_DEFAULT answer it too rather
   than wait for ever, as mtx_lock answers thrd_error. */
#include <errno.h>
#include <pthread.h>

int pthread_mutex_lock(pthread_mutex_t *mutex)
{
    int r = pthread_mutex_trylock(mutex);

    return r == EBUSY ? EDEADLK : r;
}
