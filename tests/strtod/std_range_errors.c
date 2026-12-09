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
    sd("1.7976931348623157e308");
    sd("1.7976931348623158e308");
    sd("1.7976931348623159e308");
    sd("-1e309");
    sd("1e400");
    sd("2.2250738585072014e-308");
    sd("2.2250738585072013e-308");
    sd("2.2250738585072012e-308");
    sd("2.22507385850720113605e-308");
    sd("1e-320");
    sd("4.9406564584124654e-324");
    sd("2.4703282292062327e-324");
    sd("2.4703282292062328e-324");
    sd("1e-400");
    sd("-1e-400");
    sd("0e-400");
    sd("0x1p-1074");
    sd("3e-324");
    sd("7e-324");
    return 0;
}
