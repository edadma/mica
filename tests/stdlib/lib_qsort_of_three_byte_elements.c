// Records of three bytes, ordered by `memcmp`.
#include "test.h"
#include "stdlib_prelude.h"
static int cmp3(const void *a, const void *b) { return memcmp(a, b, 3); }
int main(void) {
    char r[7][3] = { "dog", "cat", "ant", "cow", "bee", "cab", "dab" };
    int i;
    qsort(r, 7, 3, cmp3);
    for (i = 0; i < 7; i++) { putchar(r[i][0]); putchar(r[i][1]); putchar(r[i][2]); putchar(' '); }
    nl();
    return 0;
}
