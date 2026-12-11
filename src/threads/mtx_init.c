/* mtx_init: makes *mtx an unlocked mutex of type type (C11 §7.26.4.2), one of mtx_plain, mtx_timed,
   mtx_plain | mtx_recursive and mtx_timed | mtx_recursive, answering thrd_success; any other type
   answers thrd_error, *mtx untouched. */
#include <threads.h>

int mtx_init(mtx_t *mtx, int type)
{
    if (type & ~(mtx_timed | mtx_recursive))
        return thrd_error;
    mtx->__type = (unsigned char)type;
    mtx->__count = 0;
    return thrd_success;
}
