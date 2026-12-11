/* cexp, cexpf and cexpl at every line of Annex G.6.3.1 and its conjugate (cexp(conj z) =
   conj(cexp z)), where the signs G leaves open are +0 + i0·sign(y) for -∞ + i±∞ and +0 + i0 for
   -∞ + iNaN; then e^±1, a real part overflowing and underflowing, and one beyond exp's overflow whose
   real part is finite. */
#include "cx_prelude.h"

int main(void)
{
    const double v[][2] = {
        {0.0, 0.0}, {-0.0, 0.0}, {0.0, -0.0}, {-0.0, -0.0}, {1.0, INFINITY}, {1.0, -INFINITY}, {1.0, NAN},
        {INFINITY, 0.0}, {INFINITY, -0.0}, {-INFINITY, 1.0}, {-INFINITY, 2.0}, {-INFINITY, -1.0},
        {INFINITY, 1.0}, {INFINITY, 2.0}, {INFINITY, 4.0}, {-INFINITY, INFINITY}, {-INFINITY, -INFINITY},
        {INFINITY, INFINITY}, {INFINITY, -INFINITY}, {-INFINITY, NAN}, {INFINITY, NAN}, {NAN, 0.0},
        {NAN, -0.0}, {NAN, 1.0}, {NAN, INFINITY}, {NAN, NAN}, {1.0, 0.0}, {-1.0, -0.0}, {800.0, 0.0},
        {-800.0, 0.0}, {-800.0, 1.0},
    };
    double complex d;
    float complex f;

    for (unsigned i = 0; i < sizeof v / sizeof v[0]; i++) {
        cx_d("z  ", CMPLX(v[i][0], v[i][1]));
        cx_d("  d", cexp(CMPLX(v[i][0], v[i][1])));
        cx_f("  f", cexpf(CMPLXF(v[i][0], v[i][1])));
        cx_l("  l", cexpl(CMPLXL(v[i][0], v[i][1])));
    }
    d = cexp(CMPLX(710.0, 1.0));
    f = cexpf(CMPLXF(89.0f, 1.0f));
    printf("beyond exp's overflow: %d %d %d %d\n", isfinite(creal(d)), isinf(cimag(d)), isfinite(crealf(f)),
        isinf(cimagf(f)));
    return 0;
}
