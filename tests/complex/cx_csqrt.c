/* csqrt, csqrtf and csqrtl at every line of Annex G.6.4.2 and its conjugate (csqrt(conj z) =
   conj(csqrt z)), where the sign G leaves open is NaN + i∞ for -∞ + iNaN; then the branch cut along the
   negative real axis with both signed zeros (+i sqrt|x| above it, -i sqrt|x| below), the axes, and
   moduli scaled on the way: beyond 2^1020 and below 2^-1000. */
#include "cx_prelude.h"

/* Each z, then csqrt z with csqrtf's and csqrtl's where they differ (cx_dfl). */

int main(void)
{
    const double v[][2] = {
        {0.0, 0.0}, {0.0, -0.0}, {-0.0, 0.0}, {-0.0, -0.0},
        {1.0, INFINITY}, {1.0, -INFINITY}, {-1.0, INFINITY}, {0.0, -INFINITY}, {INFINITY, INFINITY},
        {-INFINITY, -INFINITY}, {NAN, INFINITY}, {NAN, -INFINITY},
        {1.0, NAN}, {-0.0, NAN},
        {-INFINITY, 1.0}, {-INFINITY, -1.0}, {-INFINITY, 0.0}, {-INFINITY, -0.0},
        {INFINITY, 1.0}, {INFINITY, -1.0}, {INFINITY, 0.0}, {INFINITY, -0.0},
        {-INFINITY, NAN}, {INFINITY, NAN},
        {NAN, 1.0}, {NAN, -0.0}, {NAN, NAN},
        {-4.0, 0.0}, {-4.0, -0.0}, {-1.0, 0.0}, {-1.0, -0.0}, {-0x1p-1074, 0.0}, {-0x1p-1074, -0.0},
        {4.0, 0.0}, {4.0, -0.0}, {0.0, 2.0}, {0.0, -2.0}, {-0.0, 8.0}, {3.0, 4.0}, {3.0, -4.0}, {-3.0, 4.0},
        {-3.0, -4.0}, {0x1p1023, 0x1p1023}, {-0x1p1023, -0x1p1022}, {0x1p-1074, 0x1p-1074},
        {-0x1p-1060, 0x1p-1070},
    };

    for (unsigned i = 0; i < sizeof v / sizeof v[0]; i++) {
        cx_d("z", CMPLX(v[i][0], v[i][1]));
        cx_dfl("  ", csqrt(CMPLX(v[i][0], v[i][1])), csqrtf(CMPLXF(v[i][0], v[i][1])),
            csqrtl(CMPLXL(v[i][0], v[i][1])));
    }
    /* A float's own large and small moduli. */
    cx_f("f 2^127 + i2^127   ", csqrtf(CMPLXF(0x1p127f, 0x1p127f)));
    cx_f("f -2^127 - i2^126  ", csqrtf(CMPLXF(-0x1p127f, -0x1p126f)));
    cx_f("f 2^-149 + i2^-149 ", csqrtf(CMPLXF(0x1p-149f, 0x1p-149f)));
    cx_f("f -2^-149 + i0     ", csqrtf(CMPLXF(-0x1p-149f, 0.0f)));
    return 0;
}
