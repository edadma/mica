/* Type-generic math (C17 §7.25, README.md § tgmath.h): math.h and complex.h, and a macro for each of
   their functions that has an f and an l form, calling the form its generic arguments choose. Each
   macro is a generic selection (§6.5.1.1) and nothing else, so any C11 compiler takes it. The
   selection's controlling expression is not evaluated, and the chosen function is called with the
   arguments once, so each argument is evaluated exactly once.

   What is chosen (§7.25p3): long double's function where any generic argument is long double; else
   double's where any is double or of an integer type; else float's. Where any is complex the function
   is the complex one of that type. A compiler that defines __STDC_NO_COMPLEX__ gets math.h alone and
   the real choices alone: complex.h is not included, and carg, cimag, conj, cproj and creal, which
   have no real function, are not defined. */
#ifndef _TGMATH_H
#define _TGMATH_H

#include <math.h>

/* __yalibc_tg_t(x) is a zero of the type x chooses by: x's own where that is a floating type, double
   where it is anything else (an integer). The sum of several arguments' zeros has the type the usual
   arithmetic conversions give them (§6.3.1.8), which is the type §7.25p3 determines.
   __yalibc_tg_r chooses among a real function's three forms by the type of t, and __yalibc_tg_rc
   among those and a complex function's three. */
#define __yalibc_tg_r(t, f, d, l) _Generic(t, float: f, long double: l, default: d)

#ifdef __STDC_NO_COMPLEX__

#define __yalibc_tg_t(x) _Generic((x), float: 0.0f, long double: 0.0L, default: 0.0)
#define __yalibc_tg_rc(t, f, d, l, cf, cd, cl) _Generic(t, float: f, long double: l, default: d)

#else

#include <complex.h>

#define __yalibc_tg_t(x) _Generic((x), float: 0.0f, long double: 0.0L, \
    float _Complex: (float _Complex)0, double _Complex: (double _Complex)0, \
    long double _Complex: (long double _Complex)0, default: 0.0)
#define __yalibc_tg_rc(t, f, d, l, cf, cd, cl) _Generic(t, float: f, long double: l, \
    float _Complex: cf, double _Complex: cd, long double _Complex: cl, default: d)

/* The macros with no real function (§7.25p6): a real argument chooses the complex function of its
   type, an integer double's. */
#define carg(z) __yalibc_tg_rc((z), cargf, carg, cargl, cargf, carg, cargl)(z)
#define cimag(z) __yalibc_tg_rc((z), cimagf, cimag, cimagl, cimagf, cimag, cimagl)(z)
#define conj(z) __yalibc_tg_rc((z), conjf, conj, conjl, conjf, conj, conjl)(z)
#define cproj(z) __yalibc_tg_rc((z), cprojf, cproj, cprojl, cprojf, cproj, cprojl)(z)
#define creal(z) __yalibc_tg_rc((z), crealf, creal, creall, crealf, creal, creall)(z)

#endif

/* The macros with a real and a complex function (§7.25p4). */
#define acos(x) __yalibc_tg_rc((x), acosf, acos, acosl, cacosf, cacos, cacosl)(x)
#define asin(x) __yalibc_tg_rc((x), asinf, asin, asinl, casinf, casin, casinl)(x)
#define atan(x) __yalibc_tg_rc((x), atanf, atan, atanl, catanf, catan, catanl)(x)
#define acosh(x) __yalibc_tg_rc((x), acoshf, acosh, acoshl, cacoshf, cacosh, cacoshl)(x)
#define asinh(x) __yalibc_tg_rc((x), asinhf, asinh, asinhl, casinhf, casinh, casinhl)(x)
#define atanh(x) __yalibc_tg_rc((x), atanhf, atanh, atanhl, catanhf, catanh, catanhl)(x)
#define cos(x) __yalibc_tg_rc((x), cosf, cos, cosl, ccosf, ccos, ccosl)(x)
#define sin(x) __yalibc_tg_rc((x), sinf, sin, sinl, csinf, csin, csinl)(x)
#define tan(x) __yalibc_tg_rc((x), tanf, tan, tanl, ctanf, ctan, ctanl)(x)
#define cosh(x) __yalibc_tg_rc((x), coshf, cosh, coshl, ccoshf, ccosh, ccoshl)(x)
#define sinh(x) __yalibc_tg_rc((x), sinhf, sinh, sinhl, csinhf, csinh, csinhl)(x)
#define tanh(x) __yalibc_tg_rc((x), tanhf, tanh, tanhl, ctanhf, ctanh, ctanhl)(x)
#define exp(x) __yalibc_tg_rc((x), expf, exp, expl, cexpf, cexp, cexpl)(x)
#define log(x) __yalibc_tg_rc((x), logf, log, logl, clogf, clog, clogl)(x)
#define pow(x, y) __yalibc_tg_rc(__yalibc_tg_t(x) + __yalibc_tg_t(y), powf, pow, powl, cpowf, cpow, cpowl)(x, y)
#define sqrt(x) __yalibc_tg_rc((x), sqrtf, sqrt, sqrtl, csqrtf, csqrt, csqrtl)(x)
#define fabs(x) __yalibc_tg_rc((x), fabsf, fabs, fabsl, cabsf, cabs, cabsl)(x)

/* The macros with a real function alone (§7.25p5). frexp's and remquo's pointer, ldexp's and
   scalbn's int, scalbln's long and nexttoward's long double are not generic and choose nothing. */
#define atan2(y, x) __yalibc_tg_r(__yalibc_tg_t(y) + __yalibc_tg_t(x), atan2f, atan2, atan2l)(y, x)
#define cbrt(x) __yalibc_tg_r((x), cbrtf, cbrt, cbrtl)(x)
#define ceil(x) __yalibc_tg_r((x), ceilf, ceil, ceill)(x)
#define copysign(x, y) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y), copysignf, copysign, copysignl)(x, y)
#define erf(x) __yalibc_tg_r((x), erff, erf, erfl)(x)
#define erfc(x) __yalibc_tg_r((x), erfcf, erfc, erfcl)(x)
#define exp2(x) __yalibc_tg_r((x), exp2f, exp2, exp2l)(x)
#define expm1(x) __yalibc_tg_r((x), expm1f, expm1, expm1l)(x)
#define fdim(x, y) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y), fdimf, fdim, fdiml)(x, y)
#define floor(x) __yalibc_tg_r((x), floorf, floor, floorl)(x)
#define fma(x, y, z) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y) + __yalibc_tg_t(z), fmaf, fma, fmal)(x, y, z)
#define fmax(x, y) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y), fmaxf, fmax, fmaxl)(x, y)
#define fmin(x, y) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y), fminf, fmin, fminl)(x, y)
#define fmod(x, y) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y), fmodf, fmod, fmodl)(x, y)
#define frexp(x, e) __yalibc_tg_r((x), frexpf, frexp, frexpl)(x, e)
#define hypot(x, y) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y), hypotf, hypot, hypotl)(x, y)
#define ilogb(x) __yalibc_tg_r((x), ilogbf, ilogb, ilogbl)(x)
#define ldexp(x, n) __yalibc_tg_r((x), ldexpf, ldexp, ldexpl)(x, n)
#define lgamma(x) __yalibc_tg_r((x), lgammaf, lgamma, lgammal)(x)
#define llrint(x) __yalibc_tg_r((x), llrintf, llrint, llrintl)(x)
#define llround(x) __yalibc_tg_r((x), llroundf, llround, llroundl)(x)
#define log10(x) __yalibc_tg_r((x), log10f, log10, log10l)(x)
#define log1p(x) __yalibc_tg_r((x), log1pf, log1p, log1pl)(x)
#define log2(x) __yalibc_tg_r((x), log2f, log2, log2l)(x)
#define logb(x) __yalibc_tg_r((x), logbf, logb, logbl)(x)
#define lrint(x) __yalibc_tg_r((x), lrintf, lrint, lrintl)(x)
#define lround(x) __yalibc_tg_r((x), lroundf, lround, lroundl)(x)
#define nearbyint(x) __yalibc_tg_r((x), nearbyintf, nearbyint, nearbyintl)(x)
#define nextafter(x, y) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y), nextafterf, nextafter, nextafterl)(x, y)
#define nexttoward(x, y) __yalibc_tg_r((x), nexttowardf, nexttoward, nexttowardl)(x, y)
#define remainder(x, y) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y), remainderf, remainder, remainderl)(x, y)
#define remquo(x, y, q) __yalibc_tg_r(__yalibc_tg_t(x) + __yalibc_tg_t(y), remquof, remquo, remquol)(x, y, q)
#define rint(x) __yalibc_tg_r((x), rintf, rint, rintl)(x)
#define round(x) __yalibc_tg_r((x), roundf, round, roundl)(x)
#define scalbn(x, n) __yalibc_tg_r((x), scalbnf, scalbn, scalbnl)(x, n)
#define scalbln(x, n) __yalibc_tg_r((x), scalblnf, scalbln, scalblnl)(x, n)
#define tgamma(x) __yalibc_tg_r((x), tgammaf, tgamma, tgammal)(x)
#define trunc(x) __yalibc_tg_r((x), truncf, trunc, truncl)(x)

#endif
