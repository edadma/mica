/* pthread_mutexattr_getprotocol: stores *attr's protocol in *protocol and answers 0
   (POSIX.1-2024). */
#include <pthread.h>

int pthread_mutexattr_getprotocol(const pthread_mutexattr_t *restrict attr, int *restrict protocol)
{
    *protocol = attr->__protocol;
    return 0;
}
