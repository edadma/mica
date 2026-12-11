/* cargf (C11 §7.3.9.1): the argument in [-π, π], atan2f(cimagf z, crealf z) — so its branch cut
   along the negative real axis gives π above it (an imaginary part +0) and -π below (-0), and its
   special values are atan2f's (Annex F.10.1.4). */
#include <complex.h>
#include <math.h>

float cargf(float complex z)
{
    return atan2f(cimagf(z), crealf(z));
}
