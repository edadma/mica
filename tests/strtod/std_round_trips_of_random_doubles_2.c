#include "test.h"
#include <errno.h>
static void hexn(uint64_t v, int n) { while (n-- > 0) putchar("0123456789abcdef"[(int)(v >> (4 * n)) & 15]); putchar(' '); }
static void sd(const char *s) {
    char *e; union { double d; uint64_t u; } x;
    errno = 0; x.d = strtod(s, &e);
    if (x.d != x.d) ps("nan "); else hexn(x.u, 16);
    pd(errno == ERANGE); pd((int16_t)(e - s)); nl();
}
static void sf(const char *s) {
    char *e; union { float f; uint32_t u; } x;
    errno = 0; x.f = strtof(s, &e);
    if (x.f != x.f) ps("nan "); else hexn(x.u, 8);
    pd(errno == ERANGE); pd((int16_t)(e - s)); nl();
}

static uint64_t state = 12u;
int main(void) {
    int i = 0;
    while (i < 30) {
        union { double d; uint64_t u; } x, y;
        char b[64];
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        x.u = state;
        if (!0) x.u = (x.u & 0x800FFFFFFFFFFFFFull) | ((uint64_t)(1023 - 64 + (int)((state >> 40) % 129)) << 52);
        if ((x.u >> 52 & 0x7FF) == 0x7FF) continue;
        sprintf(b, "%.17g", x.d);
        y.d = strtod(b, 0);
        ps(b); putchar(' '); pd(y.u == x.u); nl();
        i++;
    }
    return 0;
}
