// Mutex attributes: pthread_mutexattr_init's defaults (PTHREAD_MUTEX_DEFAULT, private, stalled, no
// protocol, priority ceiling 1), each one's set and get, and EINVAL with the object unchanged for a
// value that is none of the attribute's (a ceiling outside 1 to 32 among them).
// Mutexes: a default one, from a null attributes pointer, the initializer or default attributes, and
// an error-checking one answer EDEADLK to a relock and EBUSY to pthread_mutex_trylock, still held
// once; a recursive one counts its locks and is unlocked by as many unlocks, EAGAIN once the count is
// at UINT_MAX; a normal one a relock would wait on for ever answers EBUSY to a try. Unlocking an
// unlocked mutex is EPERM for every type; destroying a locked one EBUSY. pthread_mutex_consistent is
// EINVAL, robust or not, held or not. The priority ceiling of a mutex with no protocol is EINVAL to get
// or set, nothing stored; with one, pthread_mutex_setprioceiling locks the mutex, stores the old
// ceiling (where asked) and sets the new, EINVAL outside 1 to 32, EDEADLK where the thread holds a
// mutex that is not recursive, nothing changed. errno is left alone.
#include <pthread.h>
#include <limits.h>
#include "test.h"
#include "pthread_prelude.h"
static pthread_mutex_t sm = PTHREAD_MUTEX_INITIALIZER;
int main(void) {
    pthread_mutexattr_t ma;
    pthread_mutex_t m;
    int i = 9, o = 9;

    memset(&ma, 0x55, sizeof ma); errno = 0;
    en(pthread_mutexattr_init(&ma)); en(pthread_mutexattr_gettype(&ma, &i)); pd(i);
    i = 9; en(pthread_mutexattr_getpshared(&ma, &i)); pd(i); i = 9; en(pthread_mutexattr_getrobust(&ma, &i)); pd(i);
    i = 9; en(pthread_mutexattr_getprotocol(&ma, &i)); pd(i);
    i = 9; en(pthread_mutexattr_getprioceiling(&ma, &i)); pd(i); eol();

    en(pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_NORMAL)); en(pthread_mutexattr_gettype(&ma, &i)); pd(i);
    en(pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_ERRORCHECK)); pthread_mutexattr_gettype(&ma, &i); pd(i);
    en(pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_RECURSIVE)); pthread_mutexattr_gettype(&ma, &i); pd(i);
    en(pthread_mutexattr_settype(&ma, 4)); en(pthread_mutexattr_settype(&ma, -1)); pthread_mutexattr_gettype(&ma, &i); pd(i);
    en(pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_DEFAULT)); pthread_mutexattr_gettype(&ma, &i); pd(i); eol();

    en(pthread_mutexattr_setpshared(&ma, PTHREAD_PROCESS_SHARED)); pthread_mutexattr_getpshared(&ma, &i); pd(i);
    en(pthread_mutexattr_setpshared(&ma, 2)); en(pthread_mutexattr_setpshared(&ma, -1));
    pthread_mutexattr_getpshared(&ma, &i); pd(i);
    en(pthread_mutexattr_setpshared(&ma, PTHREAD_PROCESS_PRIVATE)); pthread_mutexattr_getpshared(&ma, &i); pd(i); eol();

    en(pthread_mutexattr_setrobust(&ma, PTHREAD_MUTEX_ROBUST)); pthread_mutexattr_getrobust(&ma, &i); pd(i);
    en(pthread_mutexattr_setrobust(&ma, 2)); en(pthread_mutexattr_setrobust(&ma, -1));
    pthread_mutexattr_getrobust(&ma, &i); pd(i);
    en(pthread_mutexattr_setrobust(&ma, PTHREAD_MUTEX_STALLED)); pthread_mutexattr_getrobust(&ma, &i); pd(i); eol();

    en(pthread_mutexattr_setprotocol(&ma, PTHREAD_PRIO_INHERIT)); pthread_mutexattr_getprotocol(&ma, &i); pd(i);
    en(pthread_mutexattr_setprotocol(&ma, PTHREAD_PRIO_PROTECT)); pthread_mutexattr_getprotocol(&ma, &i); pd(i);
    en(pthread_mutexattr_setprotocol(&ma, 3)); en(pthread_mutexattr_setprotocol(&ma, -1));
    pthread_mutexattr_getprotocol(&ma, &i); pd(i);
    en(pthread_mutexattr_setprotocol(&ma, PTHREAD_PRIO_NONE)); pthread_mutexattr_getprotocol(&ma, &i); pd(i); eol();

    en(pthread_mutexattr_setprioceiling(&ma, 32)); pthread_mutexattr_getprioceiling(&ma, &i); pd(i);
    en(pthread_mutexattr_setprioceiling(&ma, 0)); en(pthread_mutexattr_setprioceiling(&ma, 33));
    en(pthread_mutexattr_setprioceiling(&ma, -1)); pthread_mutexattr_getprioceiling(&ma, &i); pd(i);
    en(pthread_mutexattr_setprioceiling(&ma, 1)); pthread_mutexattr_getprioceiling(&ma, &i); pd(i);
    en(pthread_mutexattr_destroy(&ma)); eol();

    memset(&m, 0x55, sizeof m);
    en(pthread_mutex_init(&m, NULL)); pd(m.__type); pu(m.__count); pu(m.__owner); en(pthread_mutex_unlock(&m));
    en(pthread_mutex_trylock(&m)); pu(m.__count); pu(m.__owner); en(pthread_mutex_trylock(&m)); en(pthread_mutex_lock(&m));
    pu(m.__count); en(pthread_mutex_destroy(&m)); en(pthread_mutex_unlock(&m)); pu(m.__owner); en(pthread_mutex_unlock(&m));
    en(pthread_mutex_lock(&m)); en(pthread_mutex_unlock(&m)); en(pthread_mutex_destroy(&m)); eol();

    pthread_mutexattr_init(&ma); pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_ERRORCHECK);
    en(pthread_mutex_init(&m, &ma)); en(pthread_mutex_lock(&m)); en(pthread_mutex_lock(&m)); en(pthread_mutex_trylock(&m));
    en(pthread_mutex_unlock(&m)); en(pthread_mutex_unlock(&m)); eol();

    pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_RECURSIVE); pthread_mutex_init(&m, &ma);
    en(pthread_mutex_lock(&m)); en(pthread_mutex_lock(&m)); en(pthread_mutex_trylock(&m)); pu(m.__count);
    en(pthread_mutex_destroy(&m)); en(pthread_mutex_unlock(&m)); en(pthread_mutex_unlock(&m)); pu(m.__count); pu(m.__owner);
    en(pthread_mutex_unlock(&m)); pu(m.__owner); en(pthread_mutex_unlock(&m));
    pthread_mutex_lock(&m); m.__count = UINT_MAX; en(pthread_mutex_lock(&m)); en(pthread_mutex_trylock(&m));
    pd(m.__count == UINT_MAX); eol();

    pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_NORMAL); pthread_mutex_init(&m, &ma);
    en(pthread_mutex_lock(&m)); en(pthread_mutex_trylock(&m)); pu(m.__count); en(pthread_mutex_unlock(&m));
    en(pthread_mutex_unlock(&m)); eol();

    en(pthread_mutex_lock(&sm)); en(pthread_mutex_lock(&sm)); en(pthread_mutex_unlock(&sm));
    en(pthread_mutex_consistent(&sm));
    pthread_mutexattr_setrobust(&ma, PTHREAD_MUTEX_ROBUST); pthread_mutex_init(&m, &ma); pd(m.__robust);
    en(pthread_mutex_consistent(&m)); pthread_mutex_lock(&m); en(pthread_mutex_consistent(&m)); pthread_mutex_unlock(&m);
    eol();

    pthread_mutex_init(&m, NULL); i = 9;
    en(pthread_mutex_getprioceiling(&m, &i)); pd(i); en(pthread_mutex_setprioceiling(&m, 5, &o)); pd(o); pu(m.__owner); eol();

    pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_ERRORCHECK); pthread_mutexattr_setprotocol(&ma, PTHREAD_PRIO_PROTECT);
    pthread_mutexattr_setprioceiling(&ma, 7); pthread_mutex_init(&m, &ma);
    en(pthread_mutex_getprioceiling(&m, &i)); pd(i); en(pthread_mutex_setprioceiling(&m, 20, &o)); pd(o);
    en(pthread_mutex_getprioceiling(&m, &i)); pd(i); en(pthread_mutex_setprioceiling(&m, 0, &o));
    en(pthread_mutex_setprioceiling(&m, 33, &o)); pd(o); en(pthread_mutex_setprioceiling(&m, 32, NULL));
    pthread_mutex_getprioceiling(&m, &i); pd(i); pu(m.__owner); eol();

    en(pthread_mutex_lock(&m)); en(pthread_mutex_setprioceiling(&m, 3, &o)); pd(o); pthread_mutex_getprioceiling(&m, &i);
    pd(i); en(pthread_mutex_unlock(&m));
    pthread_mutexattr_setprotocol(&ma, PTHREAD_PRIO_INHERIT); pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&m, &ma); pthread_mutex_lock(&m);
    en(pthread_mutex_setprioceiling(&m, 9, &o)); pd(o); pu(m.__count); pthread_mutex_getprioceiling(&m, &i); pd(i);
    pd(errno); eol();
    return 0;
}
