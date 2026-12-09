// lfind answers the first element its comparison answers 0 for, called with the key first, or NULL,
// the count untouched; lsearch appends what it does not find, counting it, and answers the copy, and
// finds it the next time; an empty table finds nothing and lsearch fills its first slot
// (POSIX.1-2024 lsearch, lfind).
#include "test.h"
#include "posix_prelude.h"
#include <search.h>
static int ne(const void *a, const void *b) { return *(const int *)a != *(const int *)b; }
static int tens(const void *k, const void *e) { return *(const int *)k != *(const int *)e / 10; }
int main(void) {
    int t[6] = { 5, 3, 8, 3 }, u[2] = { 5, 31 }, k, *r;
    size_t n = 4, z = 0;
    k = 3; r = lfind(&k, t, &n, sizeof(int), ne); pd((int16_t)(r - t)); pd(n);
    k = 7; pd(lfind(&k, t, &n, sizeof(int), ne) == NULL); pd(n); nl();
    r = lsearch(&k, t, &n, sizeof(int), ne); pd((int16_t)(r - t)); pd(n); pd(t[4]); pd(r != &k);
    r = lsearch(&k, t, &n, sizeof(int), ne); pd((int16_t)(r - t)); pd(n);
    k = 5; r = lsearch(&k, t, &n, sizeof(int), ne); pd((int16_t)(r - t)); pd(n); nl();
    k = 3; n = 2; r = lfind(&k, u, &n, sizeof(int), tens); pd((int16_t)(r - u));
    k = 9; pd(lfind(&k, t, &z, sizeof(int), ne) == NULL); r = lsearch(&k, u, &z, sizeof(int), ne); pd((int16_t)(r - u)); pd(z); pd(u[0]); nl();
    return 0;
}
