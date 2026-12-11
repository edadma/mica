/* cpow (C11 §7.3.8.2): x^y = cexp(y clog x), the branch cut of clog's along the negative real axis,
   which Annex G.6.4.1 lets the special values follow. A real y multiplies each part of clog x alone
   (§6.3.1.8p1's real-by-complex product), so an infinity there meets no 0 · ∞. The error of clog x
   is multiplied by |y|, so the result is held to cexp's accuracy only while |y clog x| stays small
   (README.md § complex.h). */
#include <complex.h>
#include <math.h>

double complex cpow(double complex x, double complex y)
{
    double complex l = clog(x);
    double yr = creal(y), yi = cimag(y);

    if (yi == 0)
        return cexp(CMPLX(yr * creal(l), yr * cimag(l)));
    return cexp(y * l);
}
