#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[12] = { 5, 3, 9, 3, 1, 9, 0, -4, 5, 3, -32767 - 1, 32767 };
    qsort(a, 12, sizeof a[0], cmp16);
    pa(a, 12);
    return 0;
}
