/* mtx_trylock: locks *mtx if it is not locked, answering thrd_success, and thrd_busy, at once, if it
   is (C11 §7.26.4.5). The only thread that could hold it is the caller's, and a recursive mutex its
   thread holds it locks again, a step of its count, answering thrd_success; past UINT_MAX steps it
   answers thrd_error, the count kept. mtx_lock and mtx_timedlock lock through it. */
#include <limits.h>
#include <threads.h>

int mtx_trylock(mtx_t *mtx)
{
    if (mtx->__count && !(mtx->__type & mtx_recursive))
        return thrd_busy;
    if (mtx->__count == UINT_MAX)
        return thrd_error;
    mtx->__count++;
    return thrd_success;
}
