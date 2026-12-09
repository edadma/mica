#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[7] = { 4, 4, 4, 4, 4, 4, 4 };
    qsort(a, 7, sizeof a[0], cmp16);
    pa(a, 7);
    return 0;
}
