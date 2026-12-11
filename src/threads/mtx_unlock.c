/* mtx_unlock: unlocks *mtx once, answering thrd_success (C11 §7.26.4.6): a recursive mutex locked n
   times is unlocked after the nth. A mutex not locked, which C does not allow (§7.26.4.6p2), answers
   thrd_error, nothing changed. */
#include <threads.h>

int mtx_unlock(mtx_t *mtx)
{
    if (!mtx->__count)
        return thrd_error;
    mtx->__count--;
    return thrd_success;
}
