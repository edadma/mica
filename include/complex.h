/* Complex arithmetic (C11 §7.3, README.md § complex.h). For a compiler with complex types, which
   C11 §6.10.8.3 lets an implementation leave out: one that defines __STDC_NO_COMPLEX__ (b8cc does)
   need not install this header, and Bitty8 does not. Annex G is not claimed — there is no imaginary
   type, so I is _Complex_I (§7.3.1p4) — but each function gives G.6's special values. A complex
   value is an array of two of its real type, the real part first (§6.2.5p13). long double is
   binary64, as math.h says, so each l function is its double one. The functions are computed from
   math.h's own: cabs is hypot, carg is atan2, and cexp, clog, csqrt, cpow, ccosh, csinh and ctanh use
   exp, log, sqrt, cos, sin, cosh, sinh and their kin — ccos, csin and ctan being ccosh, csinh and
   ctanh at iz — and cacos, cacosh, casinh and catanh use log1p, atan2, hypot and sqrt — casin and
   catan being casinh and catanh at iz — each accurate as README.md § complex.h says. */
#ifndef _COMPLEX_H
#define _COMPLEX_H

#define complex _Complex
#define _Complex_I __builtin_complex(0.0f, 1.0f)
#define I _Complex_I

/* x + iy of each type with neither part changed — no arithmetic, so an infinity, a NaN or a signed
   zero in either part stays as it is (§7.3.9.3). */
#define CMPLX(x, y) __builtin_complex((double)(x), (double)(y))
#define CMPLXF(x, y) __builtin_complex((float)(x), (float)(y))
#define CMPLXL(x, y) __builtin_complex((long double)(x), (long double)(y))

double creal(double complex z);
float crealf(float complex z);
long double creall(long double complex z);
double cimag(double complex z);
float cimagf(float complex z);
long double cimagl(long double complex z);
double complex conj(double complex z);
float complex conjf(float complex z);
long double complex conjl(long double complex z);
double complex cproj(double complex z);
float complex cprojf(float complex z);
long double complex cprojl(long double complex z);
double carg(double complex z);
float cargf(float complex z);
long double cargl(long double complex z);
double cabs(double complex z);
float cabsf(float complex z);
long double cabsl(long double complex z);

double complex cacos(double complex z);
float complex cacosf(float complex z);
long double complex cacosl(long double complex z);
double complex casin(double complex z);
float complex casinf(float complex z);
long double complex casinl(long double complex z);
double complex catan(double complex z);
float complex catanf(float complex z);
long double complex catanl(long double complex z);
double complex ccos(double complex z);
float complex ccosf(float complex z);
long double complex ccosl(long double complex z);
double complex csin(double complex z);
float complex csinf(float complex z);
long double complex csinl(long double complex z);
double complex ctan(double complex z);
float complex ctanf(float complex z);
long double complex ctanl(long double complex z);
double complex cacosh(double complex z);
float complex cacoshf(float complex z);
long double complex cacoshl(long double complex z);
double complex casinh(double complex z);
float complex casinhf(float complex z);
long double complex casinhl(long double complex z);
double complex catanh(double complex z);
float complex catanhf(float complex z);
long double complex catanhl(long double complex z);
double complex ccosh(double complex z);
float complex ccoshf(float complex z);
long double complex ccoshl(long double complex z);
double complex csinh(double complex z);
float complex csinhf(float complex z);
long double complex csinhl(long double complex z);
double complex ctanh(double complex z);
float complex ctanhf(float complex z);
long double complex ctanhl(long double complex z);

double complex cexp(double complex z);
float complex cexpf(float complex z);
long double complex cexpl(long double complex z);
double complex clog(double complex z);
float complex clogf(float complex z);
long double complex clogl(long double complex z);
double complex csqrt(double complex z);
float complex csqrtf(float complex z);
long double complex csqrtl(long double complex z);
double complex cpow(double complex x, double complex y);
float complex cpowf(float complex x, float complex y);
long double complex cpowl(long double complex x, long double complex y);

#endif
