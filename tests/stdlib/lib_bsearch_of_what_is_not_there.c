#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[6] = { -9, -2, 0, 4, 5, 100 };
    int16_t keys[6] = { -32767 - 1, -10, -1, 3, 99, 32767 }, i;
    for (i = 0; i < 6; i++) pp(bsearch(&keys[i], a, 6, sizeof a[0], cmp16), a);
    nl();
    return 0;
}
