/* pthread_condattr_destroy: destroys the attributes *attr and answers 0 (POSIX.1-2024). The object
   holds nothing to release and is left as it was. */
#include <pthread.h>

int pthread_condattr_destroy(pthread_condattr_t *attr)
{
    (void)attr;
    return 0;
}
