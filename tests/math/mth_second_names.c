// The functions that are another under a second name: each long double form of math.h's functions,
// strtold and wcstold, nearbyint (rint), ldexp (scalbn) and nexttoward (nextafter) in each form. Each
// answers the bits of the function it equals, and the values worked by hand.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

static int count, good;

static void same(const char *name, long double got, double want)
{
    union { double d; unsigned long long u; } a, b;

    a.d = (double)got;
    b.d = want;
    count++;
    if (a.u == b.u) good++;
    else printf("%s differs\n", name);
}

int main(void)
{
    volatile long double x = 0.75L, y = 2.5L, one = 1.0L;
    volatile double dx = 0.75, dy = 2.5, done = 1.0;
    volatile float fy = 2.5f, fz = 3.5f;
    const char *s = "2.5e3x";
    const wchar_t *w = L"2.5e3x";
    char *se;
    wchar_t *we;
    int q = 0, e = 0;
    long double ip = 0;

    printf("%g %g %g %g %g %g\n", nearbyint(dy), (double)nearbyintf(fz), (double)nearbyintl(-y),
           ldexp(dy, 3), (double)ldexpf(fy, 3), (double)ldexpl(y, -1));
    printf("%g %g %g %g\n", (nexttoward(done, 2.0L) - 1) * 0x1p52, (double)((nexttowardl(one, 2.0L) - 1) * 0x1p52),
           (double)((nextafterl(one, 2.0L) - 1) * 0x1p52), nexttoward(done, one));
    printf("%g", (double)strtold(s, &se));
    printf(" %d", (int)(se - s));
    printf(" %g", (double)wcstold(w, &we));
    printf(" %d\n", (int)(we - w));
    printf("%g %g %g %g %g %g\n", (double)fabsl(-y), (double)floorl(y), (double)ceill(y), (double)truncl(-y),
           (double)roundl(y), (double)sqrtl(6.25L * one));
    printf("%ld %ld %lld %lld %d\n", lroundl(y), lrintl(y), llroundl(y), llrintl(y), ilogbl(y));
    printf("%g", (double)fmodl(y, x));
    printf(" %g", (double)remquol(y, x, &q));
    printf(" %d", q);
    printf(" %g", (double)frexpl(y, &e));
    printf(" %d", e);
    printf(" %g", (double)modfl(y, &ip));
    printf(" %g\n", (double)ip);
    printf("%g %g %g %g %g %g %g %g\n", (double)scalbnl(y, 2), (double)scalblnl(y, 2L), (double)logbl(y),
           (double)copysignl(y, -x), (double)fdiml(y, x), (double)fmaxl(y, x), (double)fminl(y, x),
           (double)fmal(y, x, one));
    printf("%g %g %g %g\n", (double)hypotl(3 * one, 4 * one), (double)cbrtl(27 * one), (double)exp2l(3 * one),
           (double)log2l(8 * one));

    same("fabsl", fabsl(-x), fabs(-dx));
    same("floorl", floorl(x), floor(dx));
    same("ceill", ceill(x), ceil(dx));
    same("truncl", truncl(x), trunc(dx));
    same("roundl", roundl(x), round(dx));
    same("rintl", rintl(x), rint(dx));
    same("nearbyintl", nearbyintl(x), rint(dx));
    same("sqrtl", sqrtl(x), sqrt(dx));
    same("logbl", logbl(x), logb(dx));
    same("expl", expl(x), exp(dx));
    same("exp2l", exp2l(x), exp2(dx));
    same("expm1l", expm1l(x), expm1(dx));
    same("logl", logl(x), log(dx));
    same("log2l", log2l(x), log2(dx));
    same("log10l", log10l(x), log10(dx));
    same("log1pl", log1pl(x), log1p(dx));
    same("cbrtl", cbrtl(x), cbrt(dx));
    same("sinl", sinl(x), sin(dx));
    same("cosl", cosl(x), cos(dx));
    same("tanl", tanl(x), tan(dx));
    same("asinl", asinl(x), asin(dx));
    same("acosl", acosl(x), acos(dx));
    same("atanl", atanl(x), atan(dx));
    same("sinhl", sinhl(x), sinh(dx));
    same("coshl", coshl(x), cosh(dx));
    same("tanhl", tanhl(x), tanh(dx));
    same("asinhl", asinhl(x), asinh(dx));
    same("acoshl", acoshl(y), acosh(dy));
    same("atanhl", atanhl(x), atanh(dx));
    same("erfl", erfl(x), erf(dx));
    same("erfcl", erfcl(x), erfc(dx));
    same("lgammal", lgammal(y), lgamma(dy));
    same("tgammal", tgammal(y), tgamma(dy));

    same("fmodl", fmodl(y, x), fmod(dy, dx));
    same("remainderl", remainderl(y, x), remainder(dy, dx));
    same("copysignl", copysignl(y, -x), copysign(dy, -dx));
    same("nextafterl", nextafterl(y, x), nextafter(dy, dx));
    same("nexttowardl", nexttowardl(y, x), nextafter(dy, dx));
    same("fdiml", fdiml(y, x), fdim(dy, dx));
    same("fmaxl", fmaxl(y, x), fmax(dy, dx));
    same("fminl", fminl(y, x), fmin(dy, dx));
    same("powl", powl(y, x), pow(dy, dx));
    same("hypotl", hypotl(y, x), hypot(dy, dx));
    same("atan2l", atan2l(y, x), atan2(dy, dx));

    same("nearbyint", nearbyint(dy), rint(dy));
    same("nearbyintf", nearbyintf(fy), rintf(fy));
    same("nexttoward", nexttoward(dy, x), nextafter(dy, dx));
    same("lroundl", lroundl(y), lround(dy));
    same("llroundl", llroundl(y), llround(dy));
    same("lrintl", lrintl(y), lrint(dy));
    same("llrintl", llrintl(y), llrint(dy));
    same("remquol", remquol(y, x, &q), remquo(dy, dx, &q));
    same("frexpl", frexpl(y, &e), frexp(dy, &e));
    same("ldexp", ldexp(dy, -1070), scalbn(dy, -1070));
    same("ldexpf", ldexpf(fy, -140), scalbnf(fy, -140));
    same("ldexpl", ldexpl(y, 5), scalbn(dy, 5));
    same("scalbnl", scalbnl(y, 5), scalbn(dy, 5));
    same("scalblnl", scalblnl(y, 5L), scalbln(dy, 5L));
    same("ilogbl", ilogbl(y), ilogb(dy));
    same("nanl", nanl(""), nan(""));
    same("fmal", fmal(y, x, x), fma(dy, dx, dx));
    same("modfl", modfl(y, &ip), modf(dy, &dx));
    same("strtold", strtold("-0x1.8p-3", 0), strtod("-0x1.8p-3", 0));
    same("wcstold", wcstold(L"1e-320", 0), wcstod(L"1e-320", 0));

    printf("second names: %d of %d agree\n", good, count);
    return 0;
}
