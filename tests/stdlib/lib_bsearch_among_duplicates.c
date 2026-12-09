// Among equal elements any may be found; it compares equal to the key.
#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[7] = { 1, 3, 3, 3, 3, 3, 8 }, k = 3, n = 9;
    const int16_t *p = bsearch(&k, a, 7, sizeof a[0], cmp16);
    pu(p && *p == 3 && p >= a + 1 && p <= a + 5); pp(bsearch(&n, a, 7, sizeof a[0], cmp16), a);
    nl();
    return 0;
}
