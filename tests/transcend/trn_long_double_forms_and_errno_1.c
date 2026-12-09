#include <stdio.h>
#include <math.h>
int main(void) {
    long double x = 0.375L, y = 2.5L;
    int bad = 0;
    if (expl(x) != exp(x) || exp2l(x) != exp2(x) || expm1l(x) != expm1(x) || logl(y) != log(y)) bad++;
    if (log2l(y) != log2(y) || log10l(y) != log10(y) || log1pl(x) != log1p(x) || powl(y, x) != pow(y, x)) bad++;
    if (cbrtl(y) != cbrt(y) || hypotl(x, y) != hypot(x, y)) bad++;
    printf("long double exponentials and powers: %d failed,\n", bad);
    return 0;
}
