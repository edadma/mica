// Records of three bytes, searched with `memcmp`.
#include "test.h"
#include "stdlib_prelude.h"
static int cmp3(const void *a, const void *b) { return memcmp(a, b, 3); }
int main(void) {
    static const char r[5][3] = { "ant", "bee", "cat", "dog", "emu" };
    pp(bsearch("ant", r, 5, 3, cmp3), r); pp(bsearch("dog", r, 5, 3, cmp3), r); pp(bsearch("emu", r, 5, 3, cmp3), r);
    pp(bsearch("cow", r, 5, 3, cmp3), r); pp(bsearch("aaa", r, 5, 3, cmp3), r); pp(bsearch("zzz", r, 5, 3, cmp3), r);
    nl();
    return 0;
}
