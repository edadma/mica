// Every result is even — stricter than the ABI's alignment of 1 — and none overlaps another: each is
// filled with its own byte and read back after all are made, through `malloc`, `realloc` and `calloc`.
#include "test.h"
static unsigned char *p[24];
static uint16_t n[24];
static uint16_t odd, bad;
static void mark(uint16_t i) { uint16_t k; odd += (uint16_t)((size_t)p[i] & 1); for (k = 0; k < n[i]; k++) p[i][k] = (unsigned char)(i + 1); }
int main(void) {
    uint16_t i, k;
    for (i = 0; i < 24; i++) { n[i] = i; p[i] = malloc(i); mark(i); }
    for (i = 0; i < 24; i += 3) { free(p[i]); n[i] = 2 * i + 1; p[i] = malloc(n[i]); mark(i); }
    for (i = 1; i < 24; i += 4) { n[i] = i + 7; p[i] = realloc(p[i], n[i]); mark(i); }
    for (i = 2; i < 24; i += 5) { free(p[i]); n[i] = 3 * i; p[i] = calloc(3, i); mark(i); }
    for (i = 0; i < 24; i++) for (k = 0; k < n[i]; k++) if (p[i][k] != (unsigned char)(i + 1)) bad++;
    pu(odd); pu(bad); nl();
    return 0;
}
