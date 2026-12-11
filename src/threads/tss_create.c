/* tss_create: makes a key of thread-specific storage with destructor dtor, which may be null, and
   stores it in *key (C11 §7.26.6.1): the lowest of the __YALIBC_TSS_KEYS keys that does not exist, its
   value null. Answers thrd_success, or thrd_error, *key untouched, where all of them exist. The first
   key made hands thrd_exit the destructors' runner through __yalibc_tss_hook. */
#include "__tss.h"

/* thrd_exit's rounds (C17 §7.26.5.5p2): each key with a destructor and a non-null value (one that does
   not exist has a null value), lowest first, has its value made null and then its destructor called
   with the old value. A round that calls none ends them; TSS_DTOR_ITERATIONS rounds end them whatever
   is left. */
static void run(void)
{
    unsigned char round, k;
    int called;

    for (round = 0; round < TSS_DTOR_ITERATIONS; round++) {
        called = 0;
        for (k = 0; k < __YALIBC_TSS_KEYS; k++) {
            void *v = __yalibc_tss.values[k];

            if (v && __yalibc_tss.dtors[k]) {
                __yalibc_tss.values[k] = 0;
                __yalibc_tss.dtors[k](v);
                called = 1;
            }
        }
        if (!called)
            return;
    }
}

int tss_create(tss_t *key, tss_dtor_t dtor)
{
    unsigned char k;

    for (k = 0; k < __YALIBC_TSS_KEYS; k++)
        if (!(__yalibc_tss.used >> k & 1)) {
            __yalibc_tss.used |= (unsigned char)(1u << k);
            __yalibc_tss.values[k] = 0;
            __yalibc_tss.dtors[k] = dtor;
            __yalibc_tss_hook = run;
            *key = k;
            return thrd_success;
        }
    return thrd_error;
}
