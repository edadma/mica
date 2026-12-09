// C99 §7.20.5.1p2: the key is the first argument of every comparison.
#include "test.h"
#include "stdlib_prelude.h"
static const int16_t *the_key;
static int wrong;
static int keyed(const void *k, const void *e) { if (k != the_key) wrong++; return cmp16(k, e); }
int main(void) {
    int16_t a[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 }, k = 2, m = 10;
    the_key = &k; pp(bsearch(&k, a, 9, sizeof a[0], keyed), a);
    the_key = &m; pp(bsearch(&m, a, 9, sizeof a[0], keyed), a);
    pd(wrong);
    nl();
    return 0;
}
