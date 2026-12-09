// A fixed-seed run of 2000 `malloc`, `free` and `realloc` operations over 48 slots, each block
// filled with its own pattern and checked before it is freed or resized, after it is resized as far
// as both sizes reach, and at the end, when no two live blocks may overlap. What it prints — the
// faults found, the failed requests, the live blocks and a checksum of their bytes — does not depend
// on where the allocator puts anything; host clang's library printed the same.
#include "test.h"
#define SLOTS 48
static unsigned char *p[SLOTS];
static uint16_t n[SLOTS];
static unsigned char tag[SLOTS];
static uint16_t seed = 7, bad, nulls;
static uint16_t next(void) { seed = (uint16_t)(seed * 25173u + 13849u); return seed >> 1; }
static void fill(uint16_t i) { unsigned char *b = p[i], v = tag[i]; uint16_t k = n[i]; while (k--) *b++ = v++; }
static void check(uint16_t i, uint16_t m) { unsigned char *b = p[i], v = tag[i]; while (m--) if (*b++ != v++) bad++; }
int main(void) {
    uint16_t op, i, j, k, live = 0, sum = 0;
    for (op = 0; op < 2000; op++) {
        i = next() % SLOTS;
        if (!p[i]) {
            n[i] = next() % 120; tag[i] = (unsigned char)next();
            p[i] = malloc(n[i]);
            if (!p[i]) { nulls++; continue; }
            fill(i);
        } else if (next() % 3 == 0) {
            check(i, n[i]); free(p[i]); p[i] = NULL;
        } else {
            uint16_t m = 1 + next() % 160;
            unsigned char *q;
            check(i, n[i]);
            q = realloc(p[i], m);
            if (!q) { nulls++; continue; }
            p[i] = q;
            check(i, m < n[i] ? m : n[i]);
            n[i] = m; tag[i] = (unsigned char)next(); fill(i);
        }
    }
    for (i = 0; i < SLOTS; i++) {
        if (!p[i]) continue;
        live++;
        check(i, n[i]);
        for (k = 0; k < n[i]; k++) sum += p[i][k];
        for (j = i + 1; j < SLOTS; j++)
            if (p[j] && n[i] && n[j] && p[i] < p[j] + n[j] && p[j] < p[i] + n[i]) bad++;
    }
    pu(bad); pu(nulls); pu(live); pu(sum); nl();
    return 0;
}
