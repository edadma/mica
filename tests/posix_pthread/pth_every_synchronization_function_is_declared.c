// pthread.h declares each of its condition variable, read-write lock, barrier and spin lock functions
// and their attributes', the three that schedule a running thread, the two of the concurrency level,
// pthread_atfork and pthread_getcpuclockid with POSIX's type: a pointer of that type takes each one's
// address, 47 of them, and the program links them all.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
static int n;
#define F(decl, name) do { decl = name; if (p) n++; } while (0)
int main(void) {
    F(int (*p)(pthread_cond_t *restrict, const pthread_condattr_t *restrict), pthread_cond_init);
    F(int (*p)(pthread_cond_t *), pthread_cond_destroy);
    F(int (*p)(pthread_cond_t *restrict, pthread_mutex_t *restrict), pthread_cond_wait);
    F(int (*p)(pthread_cond_t *restrict, pthread_mutex_t *restrict, const struct timespec *restrict), pthread_cond_timedwait);
    F(int (*p)(pthread_cond_t *restrict, pthread_mutex_t *restrict, clockid_t, const struct timespec *restrict),
      pthread_cond_clockwait);
    F(int (*p)(pthread_cond_t *), pthread_cond_signal);
    F(int (*p)(pthread_cond_t *), pthread_cond_broadcast);
    F(int (*p)(pthread_condattr_t *), pthread_condattr_init);
    F(int (*p)(pthread_condattr_t *), pthread_condattr_destroy);
    F(int (*p)(const pthread_condattr_t *restrict, clockid_t *restrict), pthread_condattr_getclock);
    F(int (*p)(pthread_condattr_t *, clockid_t), pthread_condattr_setclock);
    F(int (*p)(const pthread_condattr_t *restrict, int *restrict), pthread_condattr_getpshared);
    F(int (*p)(pthread_condattr_t *, int), pthread_condattr_setpshared);
    pd(n); eol();
    F(int (*p)(pthread_rwlock_t *restrict, const pthread_rwlockattr_t *restrict), pthread_rwlock_init);
    F(int (*p)(pthread_rwlock_t *), pthread_rwlock_destroy);
    F(int (*p)(pthread_rwlock_t *), pthread_rwlock_rdlock);
    F(int (*p)(pthread_rwlock_t *), pthread_rwlock_tryrdlock);
    F(int (*p)(pthread_rwlock_t *restrict, const struct timespec *restrict), pthread_rwlock_timedrdlock);
    F(int (*p)(pthread_rwlock_t *restrict, clockid_t, const struct timespec *restrict), pthread_rwlock_clockrdlock);
    F(int (*p)(pthread_rwlock_t *), pthread_rwlock_wrlock);
    F(int (*p)(pthread_rwlock_t *), pthread_rwlock_trywrlock);
    F(int (*p)(pthread_rwlock_t *restrict, const struct timespec *restrict), pthread_rwlock_timedwrlock);
    F(int (*p)(pthread_rwlock_t *restrict, clockid_t, const struct timespec *restrict), pthread_rwlock_clockwrlock);
    F(int (*p)(pthread_rwlock_t *), pthread_rwlock_unlock);
    F(int (*p)(pthread_rwlockattr_t *), pthread_rwlockattr_init);
    F(int (*p)(pthread_rwlockattr_t *), pthread_rwlockattr_destroy);
    F(int (*p)(const pthread_rwlockattr_t *restrict, int *restrict), pthread_rwlockattr_getpshared);
    F(int (*p)(pthread_rwlockattr_t *, int), pthread_rwlockattr_setpshared);
    pd(n); eol();
    F(int (*p)(pthread_barrier_t *restrict, const pthread_barrierattr_t *restrict, unsigned), pthread_barrier_init);
    F(int (*p)(pthread_barrier_t *), pthread_barrier_destroy);
    F(int (*p)(pthread_barrier_t *), pthread_barrier_wait);
    F(int (*p)(pthread_barrierattr_t *), pthread_barrierattr_init);
    F(int (*p)(pthread_barrierattr_t *), pthread_barrierattr_destroy);
    F(int (*p)(const pthread_barrierattr_t *restrict, int *restrict), pthread_barrierattr_getpshared);
    F(int (*p)(pthread_barrierattr_t *, int), pthread_barrierattr_setpshared);
    pd(n); eol();
    F(int (*p)(pthread_spinlock_t *, int), pthread_spin_init);
    F(int (*p)(pthread_spinlock_t *), pthread_spin_destroy);
    F(int (*p)(pthread_spinlock_t *), pthread_spin_lock);
    F(int (*p)(pthread_spinlock_t *), pthread_spin_trylock);
    F(int (*p)(pthread_spinlock_t *), pthread_spin_unlock);
    pd(n); eol();
    F(int (*p)(pthread_t, int *restrict, struct sched_param *restrict), pthread_getschedparam);
    F(int (*p)(pthread_t, int, const struct sched_param *), pthread_setschedparam);
    F(int (*p)(pthread_t, int), pthread_setschedprio);
    F(int (*p)(void), pthread_getconcurrency);
    F(int (*p)(int), pthread_setconcurrency);
    F(int (*p)(void (*)(void), void (*)(void), void (*)(void)), pthread_atfork);
    F(int (*p)(pthread_t, clockid_t *), pthread_getcpuclockid);
    pd(n); eol();
    return 0;
}
