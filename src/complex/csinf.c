/* csinf (C17 §7.3.5.5): -i csinhf(iz), as Annex G.6 defines csin. */
#include <complex.h>

float complex csinf(float complex z)
{
    float complex w = csinhf(CMPLXF(-cimagf(z), crealf(z)));

    return CMPLXF(cimagf(w), -crealf(w));
}
