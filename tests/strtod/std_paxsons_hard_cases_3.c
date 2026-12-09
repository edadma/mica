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

int main(void) {
    sd("702990899e-20");
    sd("6930161142e-48");
    sd("25933168707e+13");
    sd("596428896559e+20");
    sd("3.4e-310");
    sd("2.2250738585072012e-308");
    sd("0.1");
    sd("0.3");
    sd("9007199254740993");
    sd("9007199254740995");
    sd("1e23");
    sd("8.98846567431158e307");
    sd("4.940656458412465441765687928682213723651e-324");
    return 0;
}
