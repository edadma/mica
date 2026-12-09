#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[1] = { 5 }, k1 = 5, k2 = 4, k3 = 6;
    pp(bsearch(&k1, a, 1, sizeof a[0], cmp16), a); pp(bsearch(&k2, a, 1, sizeof a[0], cmp16), a); pp(bsearch(&k3, a, 1, sizeof a[0], cmp16), a);
    nl();
    return 0;
}
