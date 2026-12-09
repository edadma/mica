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
    sd("0");
    sd("-0");
    sd("+1");
    sd(" \t\n\v\f\r3.25x");
    sd("1.");
    sd(".5");
    sd("-.5e-1");
    sd("00.00e0");
    sd("1e");
    sd("1e+");
    sd("1e-x");
    sd("1e+2x");
    sd(".e1");
    sd(".");
    sd("+");
    sd("-");
    sd("");
    sd("x");
    sd("+-3");
    sd("- 3");
    sd("1.5e3");
    sd("1.5E+3");
    sd("15e-1");
    sd("0.000001e6");
    sd("123456789012345678901234567890");
    sd("1e5000000000");
    sd("1e-5000000000");
    sd("0e5000000000");
    sd("inf");
    sd("-INF");
    sd("infinity");
    sd("Infinity");
    sd("iNfInItY");
    sd("infin");
    sd("infx");
    sd("in");
    sd("nan");
    sd("NAN");
    sd("-nan");
    sd("nan(");
    sd("nan()");
    sd("nan(abc_123)");
    sd("nan(x");
    sd("nAn(Z)z");
    sd("na");
    return 0;
}
