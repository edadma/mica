/* __yalibc_ehalf: e^a/2 + sign · e^-a/2 for 0.5 <= a < 22, sign ±1 — cosh and sinh there (docs/libc.md
   § Transcendental functions). E = e^a/2 is a pair from __yalibc_expk; 1/(4E) = e^-a/2 is the quotient
   0.25/E corrected once by its remainder, found exactly, so the difference, which loses up to a bit
   for sinh near 0.5, is summed exactly before the one rounding. */
#include "__math.h"

double __yalibc_ehalf(double a, double sign)
{
    struct __yalibc_dd y, p;
    double eh, el, ih, il, s, e;
    int n;

    y = __yalibc_expk(a, 0, &n);
    eh = __yalibc_scale2(y.hi, n - 1);
    el = __yalibc_scale2(y.lo, n - 1);
    ih = 0.25 / eh;
    p = __yalibc_mul_dd(ih, eh);
    il = (((0.25 - p.hi) - p.lo) - ih * el) / eh;
    __YALIBC_TWO_SUM(s, e, eh, sign * ih);
    return s + (e + (el + sign * il));
}
