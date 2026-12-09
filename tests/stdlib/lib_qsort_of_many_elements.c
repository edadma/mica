// Two hundred values from a generator of the test's own: sorted, and the same values as before.
#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[200];
    uint16_t x = 7, sum = 0, after = 0, i, ordered = 1;
    for (i = 0; i < 200; i++) { x = (uint16_t)(x * 75u + 74u); a[i] = (int16_t)(x % 97u) - 48; sum += (uint16_t)a[i]; }
    qsort(a, 200, sizeof a[0], cmp16);
    for (i = 0; i < 200; i++) { after += (uint16_t)a[i]; if (i > 0 && a[i - 1] > a[i]) ordered = 0; }
    pu(ordered); pu(sum == after); pd(a[0]); pd(a[199]);
    nl();
    return 0;
}
