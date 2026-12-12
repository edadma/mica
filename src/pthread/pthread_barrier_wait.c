/* pthread_barrier_wait: waits at *barrier until as many threads as its count have reached it
   (POSIX.1-2024). A barrier of count 1 is full with the calling thread, which goes on at once as
   the one thread released that is answered PTHREAD_BARRIER_SERIAL_THREAD, the barrier ready for the
   next wait. A barrier of a greater count needs threads there are none of and would never fill: it
   answers EDEADLK rather than wait for ever, nobody left waiting at it. */
#include <errno.h>
#include <pthread.h>

int pthread_barrier_wait(pthread_barrier_t *barrier)
{
    return barrier->__count == 1 ? PTHREAD_BARRIER_SERIAL_THREAD : EDEADLK;
}
