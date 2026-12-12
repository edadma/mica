/* casinf (C17 §7.3.5.2): -i casinhf(iz), as Annex G.6 defines casin. */
#include <complex.h>

float complex casinf(float complex z)
{
    float complex w = casinhf(CMPLXF(-cimagf(z), crealf(z)));

    return CMPLXF(cimagf(w), -crealf(w));
}
