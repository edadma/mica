/* cpow (C11 §7.3.8.2): x^y = cexp(y clog x), the branch cut of clog's along the negative real axis,
   which Annex G.6.4.1 lets the special values follow. A real y multiplies each part of clog x alone
   (§6.3.1.8p1's real-by-complex product), so an infinity there meets no 0 · ∞. For a finite nonzero
   x and a finite y, __yalibc_cpow_k carries log x and y log x as pairs, so the result keeps D11's
   bound while |y log x| stays below 2^12 (README.md § complex.h); the rest are the formula in
   double, whose results are special values. */
#include <complex.h>
#include <math.h>
#include "__complex.h"

double complex cpow(double complex x, double complex y)
{
    double complex l;
    double xr = creal(x), xi = cimag(x), yr = creal(y), yi = cimag(y);

    if (isfinite(xr) && isfinite(xi) && (xr != 0 || xi != 0) && isfinite(yr) && isfinite(yi))
        return __yalibc_cpow_k(xr, xi, yr, yi);
    l = clog(x);
    if (yi == 0)
        return cexp(CMPLX(yr * creal(l), yr * cimag(l)));
    return cexp(y * l);
}
