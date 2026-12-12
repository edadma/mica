// A block's header is a size_t whatever its width, and a block's bytes end before the next block's
// header: 40 blocks of 1 to 40 bytes are each filled to the last byte and read back, every second one
// is freed and made again at another size, each grows through realloc with its bytes kept, and all are
// freed — the heap still in one piece, so a block of all their bytes together starts where the lowest
// of them did. Each line: the null pointers answered and the bytes that changed.
#include "test.h"
#define N 40
static unsigned char *p[N], *low;
static uint16_t n[N];
static uint16_t nulls, bad;
static void eol(void) { putchar('.'); nl(); }
static void made(uint16_t i) {
    uint16_t k;
    if (!p[i]) { nulls++; n[i] = 0; return; }
    if (!low || (uintptr_t)p[i] < (uintptr_t)low) low = p[i];
    for (k = 0; k < n[i]; k++) p[i][k] = (unsigned char)(i + 1);
}
static void check(void) {
    uint16_t i, k;
    for (i = 0; i < N; i++) for (k = 0; k < n[i]; k++) if (p[i][k] != (unsigned char)(i + 1)) bad++;
    pu(nulls); pu(bad); eol();
}
int main(void) {
    uint16_t i, total = 0;
    unsigned char *q;
    for (i = 0; i < N; i++) { n[i] = i + 1; p[i] = malloc(n[i]); made(i); }
    check();
    for (i = 0; i < N; i += 2) { free(p[i]); n[i] = N - i; p[i] = malloc(n[i]); made(i); }
    check();
    for (i = 0; i < N; i++) { p[i] = realloc(p[i], 2 * n[i] + 1); if (!p[i]) { nulls++; n[i] = 0; } }
    check();
    for (i = 0; i < N; i++) { n[i] = 2 * n[i] + 1; made(i); }
    check();
    for (i = 0; i < N; i++) { total += n[i]; free(p[i]); }
    q = malloc(total);
    pu(q != NULL); pu(q == low); eol();
    return 0;
}
