// Each element of an odd and an even number of them is found where it is, the ends among them.
#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int16_t a[7] = { -9, -2, 0, 4, 5, 100, 32767 }, i;
    for (i = 0; i < 7; i++) pp(bsearch(&a[i], a, 7, sizeof a[0], cmp16), a);
    nl();
    for (i = 0; i < 6; i++) pp(bsearch(&a[i], a, 6, sizeof a[0], cmp16), a);
    nl();
    return 0;
}
