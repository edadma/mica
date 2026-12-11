// The waits that end at a TIME_UTC-based calendar time, the clock starting at the .time and going on
// in whole seconds. mtx_timedlock on a timed mutex its thread holds, not recursive, gives up with
// thrd_timedout: at once for a time passed or reached (the deadline from timespec_get, 5 s back, and
// the very second now), after a wait for the next second, time() reading it after; still held once.
// A time with tv_nsec 1000000000 or -1, or a negative tv_sec, answers thrd_error at once. Condition
// variables: cnd_init, cnd_signal and cnd_broadcast succeed, cnd_wait answers thrd_error (no thread
// could signal), the mutex still held twice; cnd_timedwait on a mutex not held answers thrd_error, and
// on one held twice waits for the time and answers thrd_timedout with the mutex held twice again (a
// time reached at once; a time half a second into the next second until the one after it); an
// invalid time answers thrd_error, the mutex held as before. errno is left alone.
#include <errno.h>
#include <threads.h>
#include "test.h"
#include "tm_prelude.h"
static void eol(void) { putchar('.'); nl(); }
static struct timespec at(long long s, long ns) { struct timespec t; t.tv_sec = s; t.tv_nsec = ns; return t; }
int main(void) {
    struct timespec now, t;
    mtx_t m, r, u;
    cnd_t c;
    errno = 0;
    pd(timespec_get(&now, TIME_UTC)); pll(now.tv_sec); eol();
    mtx_init(&m, mtx_timed); mtx_lock(&m);
    t = at(now.tv_sec - 5, 0); pd(mtx_timedlock(&m, &t));
    t = at(now.tv_sec, 0); pd(mtx_timedlock(&m, &t)); pu(m.__count); pll(time(NULL)); eol();
    t = at(now.tv_sec, 1000000000L); pd(mtx_timedlock(&m, &t));
    t = at(now.tv_sec, -1); pd(mtx_timedlock(&m, &t));
    t = at(-1, 0); pd(mtx_timedlock(&m, &t)); pu(m.__count); eol();
    t = at(now.tv_sec + 1, 0); pd(mtx_timedlock(&m, &t)); pll(time(NULL)); pu(m.__count); eol();
    mtx_init(&r, mtx_timed | mtx_recursive); mtx_lock(&r); mtx_lock(&r);
    pd(cnd_init(&c)); pd(cnd_signal(&c)); pd(cnd_broadcast(&c)); pd(cnd_wait(&c, &r)); pu(r.__count); eol();
    mtx_init(&u, mtx_plain);
    t = at(now.tv_sec - 5, 0); pd(cnd_timedwait(&c, &u, &t)); pu(u.__count); eol();
    t = at(now.tv_sec + 1, 0); pd(cnd_timedwait(&c, &r, &t)); pu(r.__count); pll(time(NULL)); eol();
    t = at(now.tv_sec + 1, 500000000L); pd(cnd_timedwait(&c, &r, &t)); pu(r.__count); pll(time(NULL)); eol();
    t = at(now.tv_sec, 1000000000L); pd(cnd_timedwait(&c, &r, &t));
    t = at(now.tv_sec, -1); pd(cnd_timedwait(&c, &r, &t));
    t = at(-1, 0); pd(cnd_timedwait(&c, &r, &t)); pu(r.__count); eol();
    cnd_destroy(&c);
    pd(mtx_unlock(&r)); pd(mtx_unlock(&r)); pd(mtx_unlock(&r)); pd(errno); eol();
    return 0;
}
