/* pthread_condattr_init: makes *attr the default condition variable attributes and answers 0
   (POSIX.1-2024): the clock CLOCK_REALTIME, and PTHREAD_PROCESS_PRIVATE. */
#include <pthread.h>

int pthread_condattr_init(pthread_condattr_t *attr)
{
    attr->__clock = CLOCK_REALTIME;
    attr->__pshared = PTHREAD_PROCESS_PRIVATE;
    return 0;
}
