/* cpowf (C11 §7.3.8.2): x^y = cexpf(y clogf x), the branch cut of clogf's along the negative real
   axis, which Annex G.6.4.1 lets the special values follow. A real y multiplies each part of clogf x
   alone (§6.3.1.8p1's real-by-complex product), so an infinity there meets no 0 · ∞. For a finite
   nonzero x and a finite y the result is __yalibc_cpow_k's in double, rounded to float, which keeps
   D11's bound while |y log x| stays below 2^12 (README.md § complex.h); the rest are the formula in
   float, whose results are special values. */
#include <complex.h>
#include <math.h>
#include "__complex.h"

float complex cpowf(float complex x, float complex y)
{
    float complex l;
    float xr = crealf(x), xi = cimagf(x), yr = crealf(y), yi = cimagf(y);

    if (isfinite(xr) && isfinite(xi) && (xr != 0 || xi != 0) && isfinite(yr) && isfinite(yi))
        return (float complex)__yalibc_cpow_k(xr, xi, yr, yi);
    l = clogf(x);
    if (yi == 0)
        return cexpf(CMPLXF(yr * crealf(l), yr * cimagf(l)));
    return cexpf(y * l);
}
