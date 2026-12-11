/* complex.h itself (C11 §7.3.1, §7.3.9.3): complex names _Complex; _Complex_I and I are the imaginary
   unit, a float complex constant expression; there is no imaginary type, so neither imaginary nor
   _Imaginary_I is defined (§7.3.1p3-5). CMPLX, CMPLXF and CMPLXL make x + iy of their type with
   neither part changed — an infinite, NaN or -0 part stays as given, where x + y*I computes 0 · ∞ or
   -0 + 0 — and each is a constant expression, so it initializes an object of static storage
   duration. A complex value is an array of two of its real type, the real part first (§6.2.5p13). */
#include "cx_prelude.h"

#ifndef complex
#error "complex is not defined"
#endif
#if !defined(_Complex_I) || !defined(I) || !defined(CMPLX) || !defined(CMPLXF) || !defined(CMPLXL)
#error "a name of complex.h is not defined"
#endif
#if defined(imaginary) || defined(_Imaginary_I)
#error "complex.h claims an imaginary type"
#endif

static const double complex sd[] = {CMPLX(1.0, INFINITY), CMPLX(-0.0, 2.0), CMPLX(NAN, -0.0),
    CMPLX(INFINITY, NAN), CMPLX(3, -4)};
static float complex sf = CMPLXF(-0.0f, -INFINITY);
static long double complex sl = CMPLXL(INFINITY, -0.0L);
static const float complex si = I;
static double complex sum = 1.0 + 2.0 * I;

int main(void)
{
    double complex z = 2.5 + 1.5 * I;
    double complex ii = I * I;
    double inf = INFINITY, mz = -0.0;
    double parts[2];

    printf("_Complex_I is float complex %d, I %d\n", _Generic(_Complex_I, float complex: 1, default: 0),
        _Generic(I, float complex: 1, default: 0));
    printf("CMPLX %d CMPLXF %d CMPLXL %d\n", _Generic(CMPLX(1, 2), double complex: 1, default: 0),
        _Generic(CMPLXF(1, 2), float complex: 1, default: 0),
        _Generic(CMPLXL(1, 2), long double complex: 1, default: 0));
    printf("sizes %d %d %d\n", sizeof(float complex) == 2 * sizeof(float),
        sizeof(double complex) == 2 * sizeof(double), sizeof(long double complex) == 2 * sizeof(long double));
    cx_f("I             ", I);
    cx_f("static I      ", si);
    cx_d("I * I         ", ii);
    cx_d("2.5 + 1.5 * I ", z);
    cx_d("static 1 + 2I ", sum);
    for (unsigned i = 0; i < sizeof sd / sizeof sd[0]; i++) {
        cx_d("static CMPLX  ", sd[i]);
        cx_r("  creal ", creal(sd[i]));
        cx_r("  cimag ", cimag(sd[i]));
    }
    cx_f("static CMPLXF ", sf);
    cx_r("  crealf ", crealf(sf));
    cx_r("  cimagf ", cimagf(sf));
    cx_l("static CMPLXL ", sl);
    cx_r("  creall ", (double)creall(sl));
    cx_r("  cimagl ", (double)cimagl(sl));

    /* At run time, against x + y*I, which multiplies y by 0 + i and adds x to 0 · y. */
    cx_d("CMPLX(1, inf)       ", CMPLX(1.0, inf));
    cx_d("1 + inf * I         ", 1.0 + inf * I);
    cx_d("CMPLX(-0, 1)        ", CMPLX(mz, 1.0));
    cx_d("-0 + 1 * I          ", mz + 1.0 * I);
    cx_d("CMPLX(1, nan)       ", CMPLX(1.0, NAN));
    cx_f("CMPLXF(inf, -0)     ", CMPLXF(inf, mz));
    cx_l("CMPLXL(-0, -inf)    ", CMPLXL(mz, -inf));
    cx_f("CMPLXF(0.1, 1e40)   ", CMPLXF(0.1, 1e40));
    printf("CMPLXF rounds each part to float %d\n", crealf(CMPLXF(0.1, 0)) == 0.1f);

    /* The layout: the real part first. */
    parts[0] = ((double *)&z)[0];
    parts[1] = ((double *)&z)[1];
    printf("as an array %g %g\n", parts[0], parts[1]);
    return 0;
}
