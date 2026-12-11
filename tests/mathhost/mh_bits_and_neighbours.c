/* The float members that read and write a float's bits: frexpf, scalblnf and scalbnf through
   __yalibc_unpackf and __yalibc_packf, nexttowardf and nextafterf, fpclassify and ilogbf, logbf,
   copysignf, fabsf, fmaxf, fminf and fdimf, at zeros, subnormals, the largest float and both signs.
   ilogbf of a zero or an infinity prints -1 where it is FP_ILOGB0 or INT_MAX, whose values follow
   int's width. (ldexpf is a port's second name for scalbnf, so the host runner would bind the host's.) */
#include <limits.h>
#include "fb_prelude.h"

static void fr(float x)
{
    int e;
    float m = frexpf(x, &e);

    fb_p("frexpf", m);
    printf("  e %d\n", e);
}

int main(void)
{
    static const float c[] = { 0.0f, -0.0f, 0x1p-149f, 0x1p-127f, 1.0f, -3.5f, INFINITY };
    unsigned i;

    fr(1.0f);
    fr(-3.5f);
    fr(0x1p-149f);
    fr(0x1.8p-140f);
    fr(1e30f);
    fr(0.0f);
    T(scalblnf(1.5f, 10L));
    T(scalblnf(1.0f, -149L));
    T(scalblnf(1.0f, -150L));
    T(scalblnf(1.5f, -149L));
    T(scalblnf(1.0f, 128L));
    T(scalblnf(0x1p-149f, 149L));
    T(scalblnf(-0x1.fffffep+127f, -253L));
    T(scalbnf(0x1.fffffep-1f, -126));
    T(scalbnf(3.0f, -150));
    T(nexttowardf(1.0f, 2.0));
    T(nexttowardf(1.0f, 0.0));
    T(nexttowardf(0.0f, 1.0));
    T(nexttowardf(-0.0f, -1.0));
    T(nexttowardf(0x1.fffffep+127f, INFINITY));
    T(nexttowardf(0x1p-149f, 0.0));
    T(nexttowardf(1.0f, 1.0 + 0x1p-40));
    T(nexttowardf(-1.0f, -1.0 - 0x1p-40));
    T(nextafterf(1.0f, 2.0f));
    T(nextafterf(-0x1p-126f, 0.0f));
    T(nextafterf(0x1.fffffep+127f, INFINITY));
    for (i = 0; i < sizeof c / sizeof c[0]; i++)
        printf("%u fpclassify %d isnormal %d ilogbf %d\n", i, fpclassify(c[i]), isnormal(c[i]),
            c[i] == 0.0f ? (ilogbf(c[i]) == FP_ILOGB0) - 2 : isinf(c[i]) ? (ilogbf(c[i]) == INT_MAX) - 2 : ilogbf(c[i]));
    T(logbf(0x1p-130f));
    T(logbf(-6.0f));
    T(copysignf(2.0f, -0.0f));
    T(fabsf(-0x1p-149f));
    T(fmaxf(-0.0f, 0x1p-149f));
    T(fminf(-1.0f, 0x1p-149f));
    T(fdimf(3.0f, 1.0f));
    T(fdimf(1.0f, 3.0f));
    return 0;
}
