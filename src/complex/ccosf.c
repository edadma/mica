/* ccosf (C17 §7.3.5.4): ccoshf(iz), as Annex G.6 defines ccos. */
#include <complex.h>

float complex ccosf(float complex z)
{
    return ccoshf(CMPLXF(-cimagf(z), crealf(z)));
}
