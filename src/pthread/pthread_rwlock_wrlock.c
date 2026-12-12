/* pthread_rwlock_wrlock: takes the write lock on *rwlock (POSIX.1-2024), as pthread_rwlock_trywrlock
   takes it. A lock held for reading or writing is held by the calling thread, the only one, which
   would wait for itself: it answers EDEADLK, as POSIX allows of a thread that already owns the
   lock. */
#include <errno.h>
#include <pthread.h>

int pthread_rwlock_wrlock(pthread_rwlock_t *rwlock)
{
    int r = pthread_rwlock_trywrlock(rwlock);

    return r == EBUSY ? EDEADLK : r;
}
