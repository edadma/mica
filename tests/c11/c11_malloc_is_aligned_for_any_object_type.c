// Every block is aligned for any object type (C17 §7.22.3p1): max_align_t is at least as aligned as
// long long, double, long double, an object pointer and a function pointer (§7.19p2), and each result
// of malloc, calloc, realloc and aligned_alloc — 40 blocks of 0 to 133 bytes, a third freed and made
// again larger, a quarter grown and a fifth shrunk — is at a multiple of its alignment, as is the
// result of aligned_alloc and posix_memalign at each greater power of two up to 64 times it. The
// lines: max_align_t's alignment below a scalar type's; the null pointers and the blocks not at a
// multiple; the blocks whose bytes changed.
#include "test.h"
#include <stdalign.h>
#include <stddef.h>
#define A alignof(max_align_t)
static unsigned char *p[40];
static uint16_t n[40];
static uint16_t nulls, off, bad;
static void mark(uint16_t i) {
    uint16_t k;
    if (!p[i]) { nulls++; n[i] = 0; return; }
    off += (uintptr_t)p[i] % A != 0;
    for (k = 0; k < n[i]; k++) p[i][k] = (unsigned char)(i + 1);
}
int main(void) {
    uint16_t i, k;
    size_t a;
    void *q;
    pu(A < alignof(long long)); pu(A < alignof(double)); pu(A < alignof(long double));
    pu(A < alignof(void *)); pu(A < alignof(void (*)(void))); pu(A < alignof(size_t));
    putchar('.'); nl();
    for (i = 0; i < 40; i++) { n[i] = (uint16_t)(i * 37 % 134); p[i] = malloc(n[i]); mark(i); }
    for (i = 0; i < 40; i += 3) { free(p[i]); n[i] = (uint16_t)(2 * n[i] + 1); p[i] = malloc(n[i]); mark(i); }
    for (i = 1; i < 40; i += 4) { n[i] = (uint16_t)(n[i] + 9); p[i] = realloc(p[i], n[i]); mark(i); }
    for (i = 2; i < 40; i += 5) { n[i] = (uint16_t)(n[i] / 3); p[i] = realloc(p[i], n[i]); mark(i); }
    for (i = 5; i < 40; i += 7) { free(p[i]); n[i] = (uint16_t)(3 * i); p[i] = calloc(3, i); mark(i); }
    for (i = 6; i < 40; i += 9) { free(p[i]); n[i] = (uint16_t)(i + 1); p[i] = aligned_alloc(A, n[i]); mark(i); }
    for (a = A, k = 0; k < 7; a *= 2, k++) {
        q = aligned_alloc(a, k + 1);
        if (!q) nulls++; else off += (uintptr_t)q % a != 0;
        free(q);
        if (a < sizeof(void *)) continue;
        q = NULL;
        if (posix_memalign(&q, a, 3 * k) || !q) nulls++; else off += (uintptr_t)q % a != 0;
        free(q);
    }
    for (i = 0; i < 40; i++) for (k = 0; k < n[i]; k++) if (p[i][k] != (unsigned char)(i + 1)) bad++;
    pu(nulls); pu(off); putchar('.'); nl();
    pu(bad); putchar('.'); nl();
    return 0;
}
