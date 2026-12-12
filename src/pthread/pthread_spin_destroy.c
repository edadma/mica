/* pthread_spin_destroy: destroys the spin lock *lock and answers 0 (POSIX.1-2024); a locked one,
   which POSIX leaves undefined, is not destroyed and answers EBUSY. The object holds nothing to
   release and is left as it was. */
#include <errno.h>
#include <pthread.h>

int pthread_spin_destroy(pthread_spinlock_t *lock)
{
    return *lock ? EBUSY : 0;
}
