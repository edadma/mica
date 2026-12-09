// No element: nothing is compared, and the answer is NULL.
#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[1] = { 5 }, k = 5;
    pp(bsearch(&k, a, 0, sizeof a[0], cmp16), a); pu(calls);
    nl();
    return 0;
}
