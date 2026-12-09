// No element: nothing is compared and nothing moves.
#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[2] = { 9, 1 };
    qsort(a, 0, sizeof a[0], cmp16);
    pa(a, 2); pu(calls);
    nl();
    return 0;
}
