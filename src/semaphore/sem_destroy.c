/* sem_destroy: destroys the unnamed semaphore *sem and answers 0 (POSIX.1-2024). No thread can be
   waiting on it, and the object holds nothing to release: it is left as it was. */
#include <semaphore.h>

int sem_destroy(sem_t *sem)
{
    (void)sem;
    return 0;
}
