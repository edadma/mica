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
    sd("0x1p-2");
    sd("0X.8P1");
    sd("0x1");
    sd("0x1.");
    sd("0x.8");
    sd("0xA.8p-3");
    sd("-0x1.fffffffffffffp1023");
    sd("0x1.fffffffffffff7ffp1023");
    sd("0x1.fffffffffffff8p1023");
    sd("0x1p1024");
    sd("0x1p-1074");
    sd("0x1p-1075");
    sd("0x1.0000000000001p-1075");
    sd("0x0.0000000000001p-1022");
    sd("0x1.fffffffffffff8p-1023");
    sd("0x1.fffffffffffff7p-1023");
    sd("0x1.00000000000008p0");
    sd("0x1.00000000000018p0");
    sd("0x1.000000000000081p0");
    sd("0x1.0000000000000800000000000000000000001p0");
    sd("0x0p99999999999");
    sd("0x");
    sd("0x.p1");
    sd("0xp1");
    sd("0x1p");
    sd("0x1p+");
    sd("0x1p-x");
    sd("0x00000000000000000000000001p0");
    sd("0x.00000000000000000000001p92");
    sd("0x1234567890abcdefABCDEFp-80");
    return 0;
}
