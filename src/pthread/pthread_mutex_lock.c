/* pthread_mutex_lock: locks *mutex (POSIX.1-2024). An unlocked mutex, or a recursive one the thread
   holds, is locked as pthread_mutex_trylock locks it. A mutex the thread holds and cannot lock again
   could only be unlocked by the thread itself: one of type PTHREAD_MUTEX_ERRORCHECK or
   PTHREAD_MUTEX_DEFAULT answers EDEADLK, still held once, and one of type PTHREAD_MUTEX_NORMAL
   deadlocks, as POSIX has it — the thread waits for ever, the handlers of the signals that arrive
   meanwhile running (pause's wait, docs/libc.md § Signals). */
#include <errno.h>
#include <unistd.h>
#include <pthread.h>

int pthread_mutex_lock(pthread_mutex_t *mutex)
{
    int r = pthread_mutex_trylock(mutex);

    if (r != EBUSY)
        return r;
    if (mutex->__type == PTHREAD_MUTEX_NORMAL)
        for (;;)
            pause();
    return EDEADLK;
}
