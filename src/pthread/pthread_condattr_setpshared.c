/* pthread_condattr_setpshared: sets whether *attr's condition variables may be shared between
   processes to pshared, PTHREAD_PROCESS_PRIVATE or PTHREAD_PROCESS_SHARED, and answers 0
   (POSIX.1-2024); EINVAL, nothing set, for any other. With one process the two make the same
   condition variable. */
#include <errno.h>
#include <pthread.h>

int pthread_condattr_setpshared(pthread_condattr_t *attr, int pshared)
{
    if (pshared != PTHREAD_PROCESS_PRIVATE && pshared != PTHREAD_PROCESS_SHARED)
        return EINVAL;
    attr->__pshared = pshared;
    return 0;
}
