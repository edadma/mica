/* pthread_mutexattr_destroy: destroys the mutex attributes object *attr and answers 0
   (POSIX.1-2024). The object holds nothing to release and is left as it was. */
#include <pthread.h>

int pthread_mutexattr_destroy(pthread_mutexattr_t *attr)
{
    (void)attr;
    return 0;
}
