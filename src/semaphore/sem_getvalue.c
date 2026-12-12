/* sem_getvalue: stores *sem's value in *sval and answers 0 (POSIX.1-2024). The value is never
   negative: no thread waits on a semaphore. */
#include <semaphore.h>

int sem_getvalue(sem_t *restrict sem, int *restrict sval)
{
    *sval = (int)sem->__value;
    return 0;
}
