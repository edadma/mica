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
    sd("3743626360493413e-165");
    sd("94080055902682397e-242");
    sd("899810892172646163e+283");
    sd("7120190517612959703e+120");
    sd("25188282901709339043e-252");
    sd("308984926168550152811e-52");
    sd("6372891218502368041059e+64");
    sd("5e-20");
    sd("67e+14");
    sd("985e+15");
    sd("7693e-42");
    sd("55895e-16");
    sd("996622e-44");
    sd("7038531e-32");
    sd("60419369e-46");
    return 0;
}
