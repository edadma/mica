/* pthread_create: starts a thread (POSIX.1-2024). yalibc has one thread and no way to start another,
   so it answers EAGAIN, the system lacking the resources to create another thread, with *thread
   untouched and start_routine never called. */
#include <errno.h>
#include <pthread.h>

int pthread_create(pthread_t *restrict thread, const pthread_attr_t *restrict attr, void *(*start_routine)(void *),
    void *restrict arg)
{
    (void)thread;
    (void)attr;
    (void)start_routine;
    (void)arg;
    return EAGAIN;
}
