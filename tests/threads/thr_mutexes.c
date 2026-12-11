// mtx_init takes the four types C names (mtx_plain, mtx_timed, each with mtx_recursive) and refuses any
// other with thrd_error, the mutex untouched. A mutex not recursive: mtx_lock locks it, a second
// mtx_lock by its only thread answers thrd_error at once (it could never be unlocked) and
// mtx_trylock thrd_busy, both leaving it held once; mtx_unlock unlocks it and then answers thrd_error,
// and mtx_trylock locks it again. A recursive one is locked by mtx_lock and mtx_trylock as many times
// as it is unlocked by mtx_unlock, a further unlock thrd_error; at UINT_MAX locks a further mtx_lock
// or mtx_trylock answers thrd_error, the count kept. mtx_timedlock refuses a type without mtx_timed,
// locked or not, with thrd_error; on a timed mutex not held it locks without reading the time (an
// invalid one too), and on a recursive timed one its thread holds it locks again. mtx_destroy leaves a
// held mutex unlocked, and mtx_init makes it again.
#include <limits.h>
#include <threads.h>
#include "test.h"
static void eol(void) { putchar('.'); nl(); }
int main(void) {
    static const int types[] = { mtx_plain, mtx_timed, mtx_plain | mtx_recursive, mtx_timed | mtx_recursive };
    static const int bad[] = { 4, 8, -1, mtx_timed | 4, 0x100 };
    struct timespec past, wrong;
    mtx_t m;
    int i;
    past.tv_sec = 0; past.tv_nsec = 0;
    wrong.tv_sec = -1; wrong.tv_nsec = 1000000000L;
    for (i = 0; i < 4; i++) { m.__count = 9; pd(mtx_init(&m, types[i])); pu(m.__type); pu(m.__count); mtx_destroy(&m); }
    eol();
    for (i = 0; i < 5; i++) { m.__type = 7; m.__count = 9; pd(mtx_init(&m, bad[i])); pu(m.__type); pu(m.__count); }
    eol();
    mtx_init(&m, mtx_plain);
    pd(mtx_lock(&m)); pd(mtx_lock(&m)); pd(mtx_trylock(&m)); pu(m.__count);
    pd(mtx_unlock(&m)); pd(mtx_unlock(&m)); pd(mtx_trylock(&m)); pd(mtx_trylock(&m)); pd(mtx_unlock(&m)); pu(m.__count); eol();
    pd(mtx_timedlock(&m, &past)); pu(m.__count); pd(mtx_lock(&m)); pd(mtx_timedlock(&m, &past)); pu(m.__count); eol();
    mtx_destroy(&m); pu(m.__count);
    mtx_init(&m, mtx_recursive);
    pd(mtx_lock(&m)); pd(mtx_trylock(&m)); pd(mtx_lock(&m)); pu(m.__count);
    pd(mtx_timedlock(&m, &past)); pu(m.__count);
    pd(mtx_unlock(&m)); pd(mtx_unlock(&m)); pd(mtx_unlock(&m)); pd(mtx_unlock(&m)); pu(m.__count); eol();
    m.__count = UINT_MAX - 1;
    pd(mtx_lock(&m)); pd(m.__count == UINT_MAX); pd(mtx_lock(&m)); pd(mtx_trylock(&m)); pd(m.__count == UINT_MAX);
    pd(mtx_unlock(&m)); pd(m.__count == UINT_MAX - 1); eol();
    mtx_init(&m, mtx_timed);
    pd(mtx_timedlock(&m, &wrong)); pu(m.__count); pd(mtx_unlock(&m)); pd(mtx_timedlock(&m, &past)); pd(mtx_unlock(&m)); eol();
    mtx_init(&m, mtx_timed | mtx_recursive);
    pd(mtx_timedlock(&m, &past)); pd(mtx_timedlock(&m, &wrong)); pd(mtx_lock(&m)); pd(mtx_trylock(&m)); pu(m.__count);
    pd(mtx_unlock(&m)); pd(mtx_unlock(&m)); pd(mtx_unlock(&m)); pd(mtx_unlock(&m)); pd(mtx_unlock(&m)); eol();
    mtx_lock(&m); mtx_lock(&m); mtx_destroy(&m); pu(m.__count); pd(mtx_init(&m, mtx_plain)); pd(mtx_lock(&m)); pd(mtx_unlock(&m)); eol();
    return 0;
}
