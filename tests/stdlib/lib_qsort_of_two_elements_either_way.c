#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[2] = { 9, 1 }, b[2] = { 1, 9 };
    qsort(a, 2, sizeof a[0], cmp16);
    qsort(b, 2, sizeof b[0], cmp16);
    pa(a, 2); pa(b, 2);
    return 0;
}
