#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[10] = { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
    qsort(a, 10, sizeof a[0], cmp16);
    pa(a, 10);
    return 0;
}
