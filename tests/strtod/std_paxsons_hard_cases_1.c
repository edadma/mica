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
    sd("9e-265");
    sd("85e-37");
    sd("623e+100");
    sd("3571e+263");
    sd("81661e+153");
    sd("920657e-23");
    sd("4603285e-24");
    sd("87575437e-309");
    sd("245540327e+122");
    sd("6138508396e+185");
    sd("83356057653e+193");
    sd("619534293513e+124");
    sd("2335141086879e+218");
    sd("36167929443327e-159");
    sd("609610927149051e-255");
    return 0;
}
