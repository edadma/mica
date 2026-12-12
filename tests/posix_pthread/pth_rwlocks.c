// Read-write locks and their attributes, the calendar clock starting at the .time and going on in
// whole seconds. The attributes start process-private and take process-shared, a value that is
// neither answering EINVAL. A new lock and PTHREAD_RWLOCK_INITIALIZER's are held by nobody, and
// unlocking one answers EPERM. The thread takes any number of read locks, each unlocked once; while
// it holds one the write lock is EBUSY to try and EDEADLK to take, and the lock EBUSY to destroy.
// While it holds the write lock every try answers EBUSY and every lock EDEADLK. A timed lock that
// cannot come ends with ETIMEDOUT, at once for a time passed and after a wait for a later one (time()
// reading it after); a tv_nsec of -1 and a clock that is neither CLOCK_REALTIME nor CLOCK_MONOTONIC
// answer EINVAL after no wait. A timed lock that can be taken is taken, the time and the clock not
// looked at. errno is left alone.
#include <pthread.h>
#include "test.h"
#include "tm_prelude.h"
#include "pthread_prelude.h"
static struct timespec at(long long s, long ns) { struct timespec t; t.tv_sec = s; t.tv_nsec = ns; return t; }
int main(void) {
    struct timespec now, t;
    pthread_rwlockattr_t ra;
    pthread_rwlock_t l, s = PTHREAD_RWLOCK_INITIALIZER;
    int sh = 99;

    errno = 0;
    clock_gettime(CLOCK_REALTIME, &now);
    en(pthread_rwlockattr_init(&ra)); en(pthread_rwlockattr_getpshared(&ra, &sh)); pd(sh == PTHREAD_PROCESS_PRIVATE);
    en(pthread_rwlockattr_setpshared(&ra, -1)); en(pthread_rwlockattr_setpshared(&ra, PTHREAD_PROCESS_SHARED));
    pthread_rwlockattr_getpshared(&ra, &sh); pd(sh == PTHREAD_PROCESS_SHARED); eol();

    en(pthread_rwlock_init(&l, &ra)); pu(l.__readers); pd(l.__writer); pu(s.__readers); pd(s.__writer);
    en(pthread_rwlock_unlock(&l)); eol();

    en(pthread_rwlock_rdlock(&l)); en(pthread_rwlock_tryrdlock(&l)); pu(l.__readers);
    en(pthread_rwlock_trywrlock(&l)); en(pthread_rwlock_wrlock(&l)); en(pthread_rwlock_destroy(&l));
    en(pthread_rwlock_unlock(&l)); en(pthread_rwlock_unlock(&l)); pu(l.__readers); en(pthread_rwlock_unlock(&l)); eol();

    en(pthread_rwlock_wrlock(&l)); pd(l.__writer); en(pthread_rwlock_trywrlock(&l)); en(pthread_rwlock_wrlock(&l));
    en(pthread_rwlock_tryrdlock(&l)); en(pthread_rwlock_rdlock(&l)); en(pthread_rwlock_destroy(&l)); pu(l.__readers); eol();

    t = at(now.tv_sec - 1, 0); en(pthread_rwlock_timedrdlock(&l, &t)); en(pthread_rwlock_timedwrlock(&l, &t));
    t = at(now.tv_sec, -1); en(pthread_rwlock_timedrdlock(&l, &t)); en(pthread_rwlock_timedwrlock(&l, &t));
    t = at(now.tv_sec + 1, 0); en(pthread_rwlock_timedrdlock(&l, &t)); pll(time(NULL));
    t = at(now.tv_sec + 2, 0); en(pthread_rwlock_timedwrlock(&l, &t)); pll(time(NULL)); eol();

    en(pthread_rwlock_clockrdlock(&l, 99, &t)); en(pthread_rwlock_clockwrlock(&l, CLOCK_PROCESS_CPUTIME_ID, &t));
    t = at(now.tv_sec + 3, 0); en(pthread_rwlock_clockrdlock(&l, CLOCK_REALTIME, &t)); pll(time(NULL));
    clock_gettime(CLOCK_MONOTONIC, &t); t.tv_sec -= 1; en(pthread_rwlock_clockwrlock(&l, CLOCK_MONOTONIC, &t));
    pd(l.__writer); pu(l.__readers); eol();

    en(pthread_rwlock_unlock(&l)); t = at(0, -1);
    en(pthread_rwlock_timedrdlock(&l, &t)); en(pthread_rwlock_clockrdlock(&l, 99, &t)); pu(l.__readers);
    en(pthread_rwlock_timedwrlock(&l, &t));
    pthread_rwlock_unlock(&l); pthread_rwlock_unlock(&l);
    en(pthread_rwlock_timedwrlock(&l, &t)); pthread_rwlock_unlock(&l);
    en(pthread_rwlock_clockwrlock(&l, 99, &t)); pd(l.__writer);
    en(pthread_rwlock_unlock(&l)); en(pthread_rwlock_destroy(&l)); en(pthread_rwlockattr_destroy(&ra));
    pll(time(NULL)); pd(errno); eol();
    return 0;
}
