/* pthread_spin_trylock: locks the spin lock *lock if it is unlocked, and answers 0 (POSIX.1-2024); a
   locked one answers EBUSY. */
#include <errno.h>
#include <pthread.h>

int pthread_spin_trylock(pthread_spinlock_t *lock)
{
    if (*lock)
        return EBUSY;
    *lock = 1;
    return 0;
}
