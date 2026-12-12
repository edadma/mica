/* pthread_barrier_destroy: destroys the barrier *barrier and answers 0 (POSIX.1-2024). No thread can
   be waiting at it, and the object holds nothing to release: it is left as it was. */
#include <pthread.h>

int pthread_barrier_destroy(pthread_barrier_t *barrier)
{
    (void)barrier;
    return 0;
}
