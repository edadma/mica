/* pthread_spin_unlock: unlocks the spin lock *lock and answers 0 (POSIX.1-2024). One that is not
   locked, which POSIX leaves undefined, answers EPERM, as pthread_mutex_unlock does. */
#include <errno.h>
#include <pthread.h>

int pthread_spin_unlock(pthread_spinlock_t *lock)
{
    if (!*lock)
        return EPERM;
    *lock = 0;
    return 0;
}
