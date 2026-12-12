/* pthread_attr_getdetachstate: stores *attr's detach state in *detachstate and answers 0
   (POSIX.1-2024). */
#include <pthread.h>

int pthread_attr_getdetachstate(const pthread_attr_t *attr, int *detachstate)
{
    *detachstate = attr->__detach;
    return 0;
}
