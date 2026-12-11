/* clog, clogf and clogl at every line of Annex G.6.3.2 and its conjugate (clog(conj z) =
   conj(clog z)): -0 ± i0 is -∞ ± iπ and +0 ± i0 is -∞ ± i0; then the branch cut along the negative
   real axis with both signed zeros (an imaginary part +0 gives +π, -0 gives -π), the axes, and a
   modulus near 1, beyond 2^1000 and below 2^-1000, each taking its own way to log |z|. */
#include "cx_prelude.h"

/* Each z, then clog z, `f` and clogf's where it is not clog's rounded, `l` and clogl's where it is
   not clog's (cx_dfl). */

int main(void)
{
    const double v[][2] = {
        {-0.0, 0.0}, {-0.0, -0.0}, {0.0, 0.0}, {0.0, -0.0},
        {1.0, INFINITY}, {1.0, -INFINITY}, {-1.0, INFINITY}, {-1.0, -INFINITY}, {0.0, INFINITY},
        {-0.0, -INFINITY}, {1.0, NAN}, {-0.0, NAN},
        {-INFINITY, 1.0}, {-INFINITY, -1.0}, {-INFINITY, 0.0}, {-INFINITY, -0.0},
        {INFINITY, 1.0}, {INFINITY, -1.0}, {INFINITY, 0.0}, {INFINITY, -0.0},
        {-INFINITY, INFINITY}, {-INFINITY, -INFINITY}, {INFINITY, INFINITY}, {INFINITY, -INFINITY},
        {-INFINITY, NAN}, {INFINITY, NAN},
        {NAN, 1.0}, {NAN, -1.0}, {NAN, 0.0}, {NAN, INFINITY}, {NAN, -INFINITY}, {NAN, NAN},
        {-1.0, 0.0}, {-1.0, -0.0}, {-4.0, 0.0}, {-4.0, -0.0}, {-0.25, 0.0}, {-0.25, -0.0},
        {1.0, 0.0}, {1.0, -0.0}, {4.0, 0.0}, {0.0, 1.0}, {0.0, -1.0}, {-0.0, 2.0},
        {0.6, 0.8}, {0.6, -0.8}, {1.0, 1e-10}, {0x1p1020, 0x1p1020}, {-0x1p1023, 0x1p1023},
        {0x1p-1060, 0x1p-1070}, {-0x1p-1074, -0.0},
    };

    for (unsigned i = 0; i < sizeof v / sizeof v[0]; i++) {
        cx_d("z", CMPLX(v[i][0], v[i][1]));
        cx_dfl("  ", clog(CMPLX(v[i][0], v[i][1])), clogf(CMPLXF(v[i][0], v[i][1])), clogl(CMPLXL(v[i][0], v[i][1])));
    }
    /* A float's own large and small moduli (a double's above are infinities and zeros as floats). */
    cx_f("f 2^126 + i2^126  ", clogf(CMPLXF(0x1p126f, 0x1p126f)));
    cx_f("f -2^127 + i2^127 ", clogf(CMPLXF(-0x1p127f, 0x1p127f)));
    cx_f("f 2^-140 + i2^-149", clogf(CMPLXF(0x1p-140f, 0x1p-149f)));
    cx_f("f -2^-149 - i0    ", clogf(CMPLXF(-0x1p-149f, -0.0f)));
    return 0;
}
