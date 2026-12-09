#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[11] = { -5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5 };
    qsort(a, 11, sizeof a[0], cmp16);
    pa(a, 11);
    return 0;
}
