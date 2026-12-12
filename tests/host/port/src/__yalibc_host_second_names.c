/* The second names a port supplies (README.md § Porting): on the host long double is binary64, as
   double is, so each long double function of math.h, strtold and wcstold is its double one; nearbyint
   is rint (there is no floating-point environment, so neither raises anything), ldexp is scalbn
   (FLT_RADIX is 2) and nexttoward is nextafter. */
#include <math.h>
#include <stdlib.h>
#include <wchar.h>

typedef char __yalibc_host_long_double_is_double[sizeof(long double) == sizeof(double) ? 1 : -1];

#define ONE(name, of) long double name(long double x) { return of((double)x); }
#define TWO(name, of) long double name(long double x, long double y) { return of((double)x, (double)y); }

ONE(fabsl, fabs) ONE(floorl, floor) ONE(ceill, ceil) ONE(truncl, trunc) ONE(roundl, round)
ONE(rintl, rint) ONE(nearbyintl, rint) ONE(sqrtl, sqrt) ONE(logbl, logb) ONE(expl, exp)
ONE(exp2l, exp2) ONE(expm1l, expm1) ONE(logl, log) ONE(log2l, log2) ONE(log10l, log10)
ONE(log1pl, log1p) ONE(cbrtl, cbrt) ONE(sinl, sin) ONE(cosl, cos) ONE(tanl, tan)
ONE(asinl, asin) ONE(acosl, acos) ONE(atanl, atan) ONE(sinhl, sinh) ONE(coshl, cosh)
ONE(tanhl, tanh) ONE(asinhl, asinh) ONE(acoshl, acosh) ONE(atanhl, atanh) ONE(erfl, erf)
ONE(erfcl, erfc) ONE(lgammal, lgamma) ONE(tgammal, tgamma)

TWO(fmodl, fmod) TWO(remainderl, remainder) TWO(copysignl, copysign) TWO(nextafterl, nextafter)
TWO(nexttowardl, nextafter) TWO(fdiml, fdim) TWO(fmaxl, fmax) TWO(fminl, fmin) TWO(powl, pow)
TWO(hypotl, hypot) TWO(atan2l, atan2)

double nearbyint(double x) { return rint(x); }
float nearbyintf(float x) { return rintf(x); }
double nexttoward(double x, long double y) { return nextafter(x, (double)y); }
long lroundl(long double x) { return lround((double)x); }
long long llroundl(long double x) { return llround((double)x); }
long lrintl(long double x) { return lrint((double)x); }
long long llrintl(long double x) { return llrint((double)x); }
long double remquol(long double x, long double y, int *quo) { return remquo((double)x, (double)y, quo); }
long double frexpl(long double x, int *exp) { return frexp((double)x, exp); }
double ldexp(double x, int exp) { return scalbn(x, exp); }
float ldexpf(float x, int exp) { return scalbnf(x, exp); }
long double ldexpl(long double x, int exp) { return scalbn((double)x, exp); }
long double scalbnl(long double x, int n) { return scalbn((double)x, n); }
long double scalblnl(long double x, long n) { return scalbln((double)x, n); }
int ilogbl(long double x) { return ilogb((double)x); }
long double nanl(const char *tag) { return nan(tag); }
long double fmal(long double x, long double y, long double z) { return fma((double)x, (double)y, (double)z); }

long double modfl(long double x, long double *iptr)
{
    double i, f = modf((double)x, &i);

    *iptr = i;
    return f;
}

long double strtold(const char *s, char **end) { return strtod(s, end); }
long double wcstold(const wchar_t *s, wchar_t **end) { return wcstod(s, end); }
