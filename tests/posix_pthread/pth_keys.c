// Thread-specific data. Before any key exists pthread_getspecific is null and pthread_setspecific
// and pthread_key_delete are EINVAL. pthread_key_create makes the lowest key that does not exist, its
// value null; a value is set, read and set null again. pthread_key_delete makes the value null
// without calling the destructor, the key is then EINVAL to set or delete, and the next key made is
// that one again, its value null. A key past PTHREAD_KEYS_MAX (128) is EINVAL to set or delete and
// null to get, whatever its low bits. All 128 keys can exist, each with its own value; one more is
// EAGAIN, the key untouched; deleted keys are made again lowest first. A return from main runs no
// destructor. errno is left alone.
#include <pthread.h>
#include <limits.h>
#include "test.h"
#include "pthread_prelude.h"
static void d(void *v) { (void)v; ps("destructor "); }
int main(void) {
    pthread_key_t k[PTHREAD_KEYS_MAX], x = 999;
    int i, bad = 0, v1, v2;

    errno = 0;
    pd(pthread_getspecific(0) == NULL); en(pthread_setspecific(0, &v1)); en(pthread_key_delete(0)); eol();
    en(pthread_key_create(&k[0], NULL)); pu(k[0]); en(pthread_key_create(&k[1], d)); pu(k[1]);
    pd(pthread_getspecific(k[0]) == NULL); pd(pthread_getspecific(k[1]) == NULL); eol();
    en(pthread_setspecific(k[0], &v1)); en(pthread_setspecific(k[1], &v2)); pd(pthread_getspecific(k[0]) == &v1);
    pd(pthread_getspecific(k[1]) == &v2); en(pthread_setspecific(k[0], NULL)); pd(pthread_getspecific(k[0]) == NULL); eol();

    pthread_setspecific(k[0], &v1); en(pthread_key_delete(k[0])); pd(pthread_getspecific(k[0]) == NULL);
    en(pthread_setspecific(k[0], &v1)); en(pthread_key_delete(k[0])); en(pthread_key_create(&x, d)); pu(x);
    pd(pthread_getspecific(x) == NULL); eol();

    en(pthread_setspecific(PTHREAD_KEYS_MAX, &v1)); en(pthread_key_delete(PTHREAD_KEYS_MAX));
    pd(pthread_getspecific(PTHREAD_KEYS_MAX) == NULL); en(pthread_setspecific((pthread_key_t)-1, &v1));
    en(pthread_setspecific(257, &v1)); en(pthread_key_delete(257)); pd(pthread_getspecific(257) == NULL);
    pd(pthread_getspecific(k[1]) == &v2); eol();

    for (i = 2; i < PTHREAD_KEYS_MAX; i++) {
        if (pthread_key_create(&k[i], NULL) != 0 || k[i] != (pthread_key_t)i) bad++;
        if (pthread_setspecific(k[i], &k[i]) != 0) bad++;
    }
    pd(bad); x = 999; en(pthread_key_create(&x, NULL)); pu(x); pd(PTHREAD_KEYS_MAX); eol();
    for (i = 2; i < PTHREAD_KEYS_MAX; i++)
        if (pthread_getspecific(k[i]) != &k[i]) bad++;
    pd(bad); en(pthread_key_delete(k[127])); en(pthread_key_delete(k[64])); en(pthread_key_create(&x, NULL)); pu(x);
    en(pthread_key_create(&x, NULL)); pu(x); en(pthread_key_create(&x, NULL)); pd(pthread_getspecific(64) == NULL);
    pd(pthread_getspecific(63) == &k[63]); pd(errno); eol();
    return 0;
}
