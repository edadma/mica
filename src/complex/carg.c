/* carg (C11 §7.3.9.1): the argument in [-π, π], atan2(cimag z, creal z) — so its branch cut along
   the negative real axis gives π above it (an imaginary part +0) and -π below (-0), and its
   special values are atan2's (Annex F.10.1.4). */
#include <complex.h>
#include <math.h>

double carg(double complex z)
{
    return atan2(cimag(z), creal(z));
}
