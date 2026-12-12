/* pthread_equal: non-zero where t1 and t2 are the same thread id, 0 where they differ
   (POSIX.1-2024). */
#include <pthread.h>

int pthread_equal(pthread_t t1, pthread_t t2)
{
    return t1 == t2;
}
