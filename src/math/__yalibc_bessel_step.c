/* __yalibc_bessel_step: k · inv · b - a in pairs, one step of the Bessel functions' recurrence
   C(k+1) = (2k/x) C(k) - C(k-1) with inv = 2/x (DLMF 10.6.1), which jn runs downward and yn upward
   (README.md § Bessel functions). */
#include <math.h>
#include "__math.h"

struct __yalibc_dd __yalibc_bessel_step(struct __yalibc_dd inv, double k, struct __yalibc_dd b, struct __yalibc_dd a)
{
    struct __yalibc_dd p = __yalibc_mul_dd(inv.hi, k), q, r;
    double c = p.lo + inv.lo * k, s, e;

    /* p.hi + c is k · inv; q its product with b. */
    q = __yalibc_mul_dd(p.hi, b.hi);
    c = q.lo + (p.hi * b.lo + c * b.hi);
    __YALIBC_TWO_SUM(s, e, q.hi, -a.hi);
    e += c - a.lo;
    __YALIBC_FAST_TWO_SUM(r.hi, r.lo, s, e);
    return r;
}
