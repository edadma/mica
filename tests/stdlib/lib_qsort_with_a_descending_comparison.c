#include "test.h"
#include "stdlib_prelude.h"
static int desc(const void *a, const void *b) { return cmp16(b, a); }
int main(void) {
    int16_t a[8] = { 3, -1, 8, 8, 0, 2, -7, 5 };
    qsort(a, 8, sizeof a[0], desc);
    pa(a, 8);
    return 0;
}
