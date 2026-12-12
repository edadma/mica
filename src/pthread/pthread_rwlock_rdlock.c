/* pthread_rwlock_rdlock: takes a read lock on *rwlock (POSIX.1-2024), as pthread_rwlock_tryrdlock
   takes it. A lock held for writing is held by the calling thread, the only one, which would wait
   for itself: it answers EDEADLK, as POSIX allows of a thread that owns the lock for writing. */
#include <errno.h>
#include <pthread.h>

int pthread_rwlock_rdlock(pthread_rwlock_t *rwlock)
{
    int r = pthread_rwlock_tryrdlock(rwlock);

    return r == EBUSY ? EDEADLK : r;
}
