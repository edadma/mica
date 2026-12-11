/* tss_delete: releases key, its value dropped and its destructor not called (C11 §7.26.6.2), so that
   tss_create may make it again. A key that does not exist, or is not one at all, is left as it is. */
#include "__tss.h"

void tss_delete(tss_t key)
{
    if (key < __YALIBC_TSS_KEYS) {
        __yalibc_tss.used &= (unsigned char)~(1u << key);
        __yalibc_tss.values[key] = 0;
    }
}
