/* creal, cimag (each z line is printed through them), conj, cproj, carg and cabs, each × d/f/l, on signed zeros, infinities and NaNs with
   each value's conjugate: conj flips the imaginary part's sign alone, a NaN's and a zero's too; cproj
   is z itself unless a part is infinite, then INFINITY + i copysign(0, cimag z), a NaN's sign
   included; carg is atan2(cimag z, creal z) with atan2's special values (F.10.1.4), its branch cut
   along the negative real axis giving +π above and -π below; cabs is hypot's (F.10.4.3), +∞ where a
   part is infinite even beside a NaN, and neither overflowing nor underflowing on the way. */
#include "cx_prelude.h"

int main(void)
{
    const double v[][2] = {
        {0.0, 0.0}, {0.0, -0.0}, {-0.0, 0.0}, {-0.0, -0.0}, {1.0, 0.0}, {1.0, -0.0}, {-1.0, 0.0},
        {-1.0, -0.0}, {0.0, 1.0}, {0.0, -1.0}, {-0.0, 1.0}, {-0.0, -1.0}, {3.0, 4.0}, {3.0, -4.0},
        {-3.0, 4.0}, {-3.0, -4.0},
        {INFINITY, 0.0}, {INFINITY, -0.0}, {-INFINITY, 0.0}, {-INFINITY, -0.0}, {INFINITY, 1.0},
        {INFINITY, -1.0}, {-INFINITY, 1.0}, {-INFINITY, -1.0}, {1.0, INFINITY}, {1.0, -INFINITY},
        {-1.0, INFINITY}, {-1.0, -INFINITY}, {0.0, INFINITY}, {-0.0, -INFINITY},
        {INFINITY, INFINITY}, {INFINITY, -INFINITY}, {-INFINITY, INFINITY}, {-INFINITY, -INFINITY},
        {INFINITY, NAN}, {-INFINITY, NAN}, {NAN, INFINITY}, {NAN, -INFINITY},
        {NAN, 0.0}, {NAN, -0.0}, {0.0, NAN}, {1.0, NAN}, {NAN, NAN},
        {0x1p1023, 0x1p1023}, {-0x1p1023, -0x1p1023}, {0x1p-1074, 0x1p-1074}, {3e-320, -4e-320},
    };

    for (unsigned i = 0; i < sizeof v / sizeof v[0]; i++) {
        double complex d = CMPLX(v[i][0], v[i][1]);
        float complex f = CMPLXF(v[i][0], v[i][1]);
        long double complex l = CMPLXL(v[i][0], v[i][1]);

        cx_dfl("z    ", d, f, l);
        cx_dfl("  conj ", conj(d), conjf(f), conjl(l));
        cx_dfl("  cproj", cproj(d), cprojf(f), cprojl(l));
        cx_rdfl("  carg ", carg(d), cargf(f), cargl(l));
        cx_rdfl("  cabs ", cabs(d), cabsf(f), cabsl(l));
    }

    /* cproj of an infinity beside a NaN of each sign: the zero takes the NaN's sign. */
    cx_d("cproj inf + i(+nan)  ", cproj(CMPLX(INFINITY, copysign(NAN, 1.0))));
    cx_d("cproj inf + i(-nan)  ", cproj(CMPLX(INFINITY, copysign(NAN, -1.0))));
    cx_f("cprojf inf + i(-nan) ", cprojf(CMPLXF(INFINITY, copysignf(NAN, -1.0f))));
    cx_l("cprojl inf + i(-nan) ", cprojl(CMPLXL(INFINITY, copysign(NAN, -1.0))));
    printf("signbit(cimag(conj(+nan))) %d\n", signbit(cimag(conj(CMPLX(1.0, copysign(NAN, 1.0))))) != 0);
    printf("signbit(cimag(conjf(+nan))) %d\n", signbit(cimagf(conjf(CMPLXF(1.0f, copysignf(NAN, 1.0f))))) != 0);
    /* A float's own extremes for cabsf. */
    cx_r("cabsf 2^127 + i2^127   ", cabsf(CMPLXF(0x1p127f, 0x1p127f)));
    cx_r("cabsf 2^-149 + i2^-149 ", cabsf(CMPLXF(0x1p-149f, 0x1p-149f)));
    cx_r("cabsf 3*2^-149 + i4*2^-149 ", cabsf(CMPLXF(0x3p-149f, 0x4p-149f)));
    return 0;
}
