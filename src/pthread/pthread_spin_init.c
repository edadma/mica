/* pthread_spin_init: makes *lock an unlocked spin lock and answers 0 (POSIX.1-2024). pshared,
   whether the lock is shared between processes, changes nothing with one process and is not read. */
#include <pthread.h>

int pthread_spin_init(pthread_spinlock_t *lock, int pshared)
{
    (void)pshared;
    *lock = 0;
    return 0;
}
