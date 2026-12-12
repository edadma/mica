/* pthread_barrierattr_init: makes *attr the default barrier attributes and answers 0
   (POSIX.1-2024): PTHREAD_PROCESS_PRIVATE. */
#include <pthread.h>

int pthread_barrierattr_init(pthread_barrierattr_t *attr)
{
    attr->__pshared = PTHREAD_PROCESS_PRIVATE;
    return 0;
}
