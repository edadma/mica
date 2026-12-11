/* mtx_lock: locks *mtx, answering thrd_success (C11 §7.26.4.3); a recursive mutex its thread holds
   is locked again, a step of its count (thrd_error past UINT_MAX). A mutex not recursive that the
   thread already holds would never be unlocked, the thread being the only one there is and waiting:
   C leaves that undefined (§7.26.4.3p2), and yalibc answers thrd_error at once, the mutex still held
   once, rather than wait for ever. */
#include <threads.h>

int mtx_lock(mtx_t *mtx)
{
    int r = mtx_trylock(mtx);

    return r == thrd_busy ? thrd_error : r;
}
