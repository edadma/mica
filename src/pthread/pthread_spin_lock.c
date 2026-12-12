/* pthread_spin_lock: locks the spin lock *lock (POSIX.1-2024), as pthread_spin_trylock locks it. A
   locked one is held by the calling thread, the only one, which would spin for ever: it answers
   EDEADLK, as POSIX allows of a thread that already holds the lock. */
#include <errno.h>
#include <pthread.h>

int pthread_spin_lock(pthread_spinlock_t *lock)
{
    int r = pthread_spin_trylock(lock);

    return r == EBUSY ? EDEADLK : r;
}
