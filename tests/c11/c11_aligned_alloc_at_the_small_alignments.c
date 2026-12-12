// aligned_alloc at the alignments every object type has (C17 §7.22.3.1): 1, 2, 4 and 8 are each
// supported whatever a pointer's size — below it, at it or above it — and give a block at a multiple
// of the alignment for a size of 1, 5 or 24, errno left alone, each block holding its own bytes while
// the others are made and freed with free. The lines: the null pointers, the blocks not at a multiple
// and errno; the blocks whose bytes changed; and the same again once all were freed.
#include "test.h"
#include <errno.h>
static void eol(void) { putchar('.'); nl(); }
static const size_t as[] = { 1, 2, 4, 8 }, ns[] = { 1, 5, 24 };
static unsigned char *p[12];
static void round_of_blocks(void) {
    uint16_t i, j, k, nulls = 0, off = 0, bad = 0;
    size_t b;
    errno = 0;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 3; j++) {
            k = 3 * i + j;
            p[k] = aligned_alloc(as[i], ns[j]);
            if (!p[k]) { nulls++; continue; }
            off += (uintptr_t)p[k] % as[i] != 0;
            memset(p[k], 'a' + k, ns[j]);
        }
    pu(nulls); pu(off); pd(errno); eol();
    for (k = 0; k < 12; k++)
        for (b = 0; p[k] && b < ns[k % 3]; b++) bad += p[k][b] != 'a' + k;
    pu(bad); eol();
    for (k = 0; k < 12; k++) free(p[k]);
}
int main(void) {
    round_of_blocks();
    round_of_blocks();
    return 0;
}
