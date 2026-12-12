/* catanf (C17 §7.3.5.3): -i catanhf(iz), as Annex G.6 defines catan. */
#include <complex.h>

float complex catanf(float complex z)
{
    float complex w = catanhf(CMPLXF(-cimagf(z), crealf(z)));

    return CMPLXF(cimagf(w), -crealf(w));
}
