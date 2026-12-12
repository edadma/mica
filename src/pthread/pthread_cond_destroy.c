/* pthread_cond_destroy: destroys the condition variable *cond and answers 0 (POSIX.1-2024). No
   thread can be waiting on it, and the object holds nothing to release: it is left as it was. */
#include <pthread.h>

int pthread_cond_destroy(pthread_cond_t *cond)
{
    (void)cond;
    return 0;
}
