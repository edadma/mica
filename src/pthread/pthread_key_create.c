/* pthread_key_create: makes a key of thread-specific data with destructor destructor, which may be
   null, and stores it in *key (POSIX.1-2024): the lowest of the PTHREAD_KEYS_MAX keys that does not
   exist, its value null. Answers 0, or EAGAIN, *key untouched, where all of them exist. The first
   key made hands pthread_exit the destructors' runner through __yalibc_pthread_key_hook. */
#include <errno.h>
#include "__pthread.h"

/* pthread_exit's rounds: each key with a destructor and a non-null value (one that does not exist
   has a null value), lowest first, has its value made null and then its destructor called with the
   old value. A round that calls none ends them; PTHREAD_DESTRUCTOR_ITERATIONS rounds end them
   whatever is left. */
static void run(void)
{
    unsigned char round, k;
    int called;

    for (round = 0; round < PTHREAD_DESTRUCTOR_ITERATIONS; round++) {
        called = 0;
        for (k = 0; k < PTHREAD_KEYS_MAX; k++) {
            void *v = __yalibc_pthread_keys.values[k];

            if (v && __yalibc_pthread_keys.dtors[k]) {
                __yalibc_pthread_keys.values[k] = 0;
                __yalibc_pthread_keys.dtors[k](v);
                called = 1;
            }
        }
        if (!called)
            return;
    }
}

int pthread_key_create(pthread_key_t *key, void (*destructor)(void *))
{
    unsigned char k;

    for (k = 0; k < PTHREAD_KEYS_MAX; k++)
        if (!(__yalibc_pthread_keys.used[k >> 3] >> (k & 7) & 1)) {
            __yalibc_pthread_keys.used[k >> 3] |= (unsigned char)(1u << (k & 7));
            __yalibc_pthread_keys.values[k] = 0;
            __yalibc_pthread_keys.dtors[k] = destructor;
            __yalibc_pthread_key_hook = run;
            *key = k;
            return 0;
        }
    return EAGAIN;
}
