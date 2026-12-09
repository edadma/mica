// `strnlen` counts to the NUL or to maxlen, whichever comes first, and never reads past maxlen bytes —
// the array of three bytes has no NUL; `strdup` and `strndup` copy into memory from malloc, `strndup` at
// most size bytes and always a NUL after them (POSIX.1-2024 strnlen, strdup, strndup).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char nn[3] = { 'x', 'y', 'z' }, pq[2] = { 'p', 'q' }, *d;
    pd(strnlen("abc", 5)); pd(strnlen("abc", 3)); pd(strnlen("abc", 2)); pd(strnlen("abc", 0)); pd(strnlen("", 4));
    pd(strnlen(nn, 3)); nl();
    d = strdup("hello"); ps(d); pd(strlen(d)); free(d);
    d = strdup(""); pd(d[0]); free(d);
    d = strndup("hello", 3); ps(d); pd(strlen(d)); free(d);
    d = strndup("hi", 10); ps(d); pd(strlen(d)); free(d);
    d = strndup("hi", 2); ps(d); pd(strlen(d)); free(d);
    d = strndup("hi", 0); pd(strlen(d)); free(d);
    d = strndup(pq, 2); ps(d); pd(strlen(d)); free(d); nl();
    return 0;
}
