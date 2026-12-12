/* cacos (C17 §7.3.5.1): the arc cosine, its real part in [0, π], the branch cuts along the real axis
   beyond ±1 — y = +0 gives the upper side, -0 the lower. cacosh z = u + iv is i cacos z where y is
   positive-signed and -i cacos z where it is not, so cacos z is |v| - iu with u's sign flipped by y's:
   every line of Annex G.6.1.1 follows from cacosh's G.6.2.1, and where G leaves the imaginary part's
   sign open, cacos(±∞ + iNaN) is NaN - i∞ (a NaN y counting as positive). */
#include <complex.h>
#include <math.h>

double complex cacos(double complex z)
{
    double y = cimag(z);
    double complex w = cacosh(z);

    return CMPLX(fabs(cimag(w)), isnan(y) ? -creal(w) : -copysign(creal(w), y));
}
