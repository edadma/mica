/* ctanf (C17 §7.3.5.6): -i ctanhf(iz), as Annex G.6 defines ctan. */
#include <complex.h>

float complex ctanf(float complex z)
{
    float complex w = ctanhf(CMPLXF(-cimagf(z), crealf(z)));

    return CMPLXF(cimagf(w), -crealf(w));
}
