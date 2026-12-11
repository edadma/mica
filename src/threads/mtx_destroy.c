/* mtx_destroy: releases what *mtx holds (C11 §7.26.4.1): nothing, a mutex being its type and count;
   it is left unlocked, its count 0. */
#include <threads.h>

void mtx_destroy(mtx_t *mtx)
{
    mtx->__count = 0;
}
