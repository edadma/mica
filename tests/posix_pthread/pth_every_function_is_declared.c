// pthread.h declares each of its thread, cancellation, once, key, attribute, mutex and mutex
// attribute functions with POSIX's type: a pointer of that type takes each one's address, 55 of them,
// and the program links them all. pthread_cleanup_push and pthread_cleanup_pop are macros.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
static int n;
#define F(decl, name) do { decl = name; if (p) n++; } while (0)
int main(void) {
    F(int (*p)(pthread_t *restrict, const pthread_attr_t *restrict, void *(*)(void *), void *restrict), pthread_create);
    F(int (*p)(pthread_t), pthread_detach);
    F(int (*p)(pthread_t, pthread_t), pthread_equal);
    F(void (*p)(void *), pthread_exit);
    F(int (*p)(pthread_t, void **), pthread_join);
    F(pthread_t (*p)(void), pthread_self);
    F(int (*p)(pthread_t), pthread_cancel);
    F(int (*p)(int, int *), pthread_setcancelstate);
    F(int (*p)(int, int *), pthread_setcanceltype);
    F(void (*p)(void), pthread_testcancel);
    F(int (*p)(pthread_once_t *, void (*)(void)), pthread_once);
    F(int (*p)(pthread_key_t *, void (*)(void *)), pthread_key_create);
    F(int (*p)(pthread_key_t), pthread_key_delete);
    F(void *(*p)(pthread_key_t), pthread_getspecific);
    F(int (*p)(pthread_key_t, const void *), pthread_setspecific);
    pd(n); eol();
    F(int (*p)(pthread_attr_t *), pthread_attr_init);
    F(int (*p)(pthread_attr_t *), pthread_attr_destroy);
    F(int (*p)(const pthread_attr_t *, int *), pthread_attr_getdetachstate);
    F(int (*p)(pthread_attr_t *, int), pthread_attr_setdetachstate);
    F(int (*p)(const pthread_attr_t *restrict, size_t *restrict), pthread_attr_getguardsize);
    F(int (*p)(pthread_attr_t *, size_t), pthread_attr_setguardsize);
    F(int (*p)(const pthread_attr_t *restrict, int *restrict), pthread_attr_getinheritsched);
    F(int (*p)(pthread_attr_t *, int), pthread_attr_setinheritsched);
    F(int (*p)(const pthread_attr_t *restrict, struct sched_param *restrict), pthread_attr_getschedparam);
    F(int (*p)(pthread_attr_t *restrict, const struct sched_param *restrict), pthread_attr_setschedparam);
    F(int (*p)(const pthread_attr_t *restrict, int *restrict), pthread_attr_getschedpolicy);
    F(int (*p)(pthread_attr_t *, int), pthread_attr_setschedpolicy);
    F(int (*p)(const pthread_attr_t *restrict, int *restrict), pthread_attr_getscope);
    F(int (*p)(pthread_attr_t *, int), pthread_attr_setscope);
    F(int (*p)(const pthread_attr_t *restrict, void **restrict, size_t *restrict), pthread_attr_getstack);
    F(int (*p)(pthread_attr_t *, void *, size_t), pthread_attr_setstack);
    F(int (*p)(const pthread_attr_t *restrict, size_t *restrict), pthread_attr_getstacksize);
    F(int (*p)(pthread_attr_t *, size_t), pthread_attr_setstacksize);
    pd(n); eol();
    F(int (*p)(pthread_mutex_t *restrict, const pthread_mutexattr_t *restrict), pthread_mutex_init);
    F(int (*p)(pthread_mutex_t *), pthread_mutex_destroy);
    F(int (*p)(pthread_mutex_t *), pthread_mutex_lock);
    F(int (*p)(pthread_mutex_t *), pthread_mutex_trylock);
    F(int (*p)(pthread_mutex_t *), pthread_mutex_unlock);
    F(int (*p)(pthread_mutex_t *restrict, const struct timespec *restrict), pthread_mutex_timedlock);
    F(int (*p)(pthread_mutex_t *restrict, clockid_t, const struct timespec *restrict), pthread_mutex_clocklock);
    F(int (*p)(pthread_mutex_t *), pthread_mutex_consistent);
    F(int (*p)(const pthread_mutex_t *restrict, int *restrict), pthread_mutex_getprioceiling);
    F(int (*p)(pthread_mutex_t *restrict, int, int *restrict), pthread_mutex_setprioceiling);
    pd(n); eol();
    F(int (*p)(pthread_mutexattr_t *), pthread_mutexattr_init);
    F(int (*p)(pthread_mutexattr_t *), pthread_mutexattr_destroy);
    F(int (*p)(const pthread_mutexattr_t *restrict, int *restrict), pthread_mutexattr_gettype);
    F(int (*p)(pthread_mutexattr_t *, int), pthread_mutexattr_settype);
    F(int (*p)(const pthread_mutexattr_t *restrict, int *restrict), pthread_mutexattr_getpshared);
    F(int (*p)(pthread_mutexattr_t *, int), pthread_mutexattr_setpshared);
    F(int (*p)(const pthread_mutexattr_t *restrict, int *restrict), pthread_mutexattr_getrobust);
    F(int (*p)(pthread_mutexattr_t *, int), pthread_mutexattr_setrobust);
    F(int (*p)(const pthread_mutexattr_t *restrict, int *restrict), pthread_mutexattr_getprotocol);
    F(int (*p)(pthread_mutexattr_t *, int), pthread_mutexattr_setprotocol);
    F(int (*p)(const pthread_mutexattr_t *restrict, int *restrict), pthread_mutexattr_getprioceiling);
    F(int (*p)(pthread_mutexattr_t *, int), pthread_mutexattr_setprioceiling);
    pd(n); eol();
#if defined(pthread_cleanup_push) && defined(pthread_cleanup_pop)
    ps("macros"); eol();
#endif
    return 0;
}
