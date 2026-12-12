/* pthread_attr_destroy: destroys the thread attributes object *attr and answers 0 (POSIX.1-2024).
   The object holds nothing to release and is left as it was. */
#include <pthread.h>

int pthread_attr_destroy(pthread_attr_t *attr)
{
    (void)attr;
    return 0;
}
