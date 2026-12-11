/* cpowf (C11 §7.3.8.2): x^y = cexpf(y clogf x) in float arithmetic, the branch cut of clogf's along
   the negative real axis, which Annex G.6.4.1 lets the special values follow. A real y multiplies
   each part of clogf x alone (§6.3.1.8p1's real-by-complex product), so an infinity there meets no
   0 · ∞. The error of clogf x is multiplied by |y|, so the result is held to cexpf's accuracy only
   while |y clogf x| stays small (README.md § complex.h). */
#include <complex.h>
#include <math.h>

float complex cpowf(float complex x, float complex y)
{
    float complex l = clogf(x);
    float yr = crealf(y), yi = cimagf(y);

    if (yi == 0)
        return cexpf(CMPLXF(yr * crealf(l), yr * cimagf(l)));
    return cexpf(y * l);
}
