/* tests/posix_math/pmath_bessel_values_and_errors.c on the host, where the float forms are members
   beside the double ones: a copy of it, kept the same as it. */
/* The Bessel functions (POSIX.1-2024 j0, y0, XSI): a value of each to four places, their symmetries
   (j0 even, j1 odd, J(-n) = (-1)^n J(n) = J(n) of -x, Y(-n) = (-1)^n Y(n)), the limits at an infinity,
   and their errors: the second kind at 0 is a pole (-HUGE_VAL, ERANGE; +HUGE_VAL for a negative odd
   order), at a negative x a domain error (NaN, EDOM); yn too great is -HUGE_VAL with ERANGE and jn too
   small 0 with ERANGE. Each line is the call, its value and errno after it (0 where none is set). */
#include <math.h>
#include <errno.h>
#include <float.h>
#include <stdio.h>

static void show(const char *call, double v)
{
    if (v != v)
        printf("%s nan %d\n", call, errno);
    else
        printf("%s %.4f %d\n", call, v, errno);
    errno = 0;
}

int main(void)
{
    errno = 0;
    show("j0(0)", j0(0.0));
    show("j0(1)", j0(1.0));
    show("j0(-1)", j0(-1.0));
    show("j0(inf)", j0(HUGE_VAL));
    show("j0(-inf)", j0(-HUGE_VAL));
    show("j0(nan)", j0(NAN));
    show("j1(0)", j1(0.0));
    show("j1(1)", j1(1.0));
    show("j1(-1)", j1(-1.0));
    show("j1(inf)", j1(HUGE_VAL));
    show("j1(nan)", j1(NAN));
    show("jn(2,1)", jn(2, 1.0));
    show("jn(0,1)", jn(0, 1.0));
    show("jn(1,-1)", jn(1, -1.0));
    show("jn(-1,1)", jn(-1, 1.0));
    show("jn(3,2.5)", jn(3, 2.5));
    show("jn(-3,2.5)", jn(-3, 2.5));
    show("jn(3,-2.5)", jn(3, -2.5));
    show("jn(-3,-2.5)", jn(-3, -2.5));
    show("jn(-2,-1)", jn(-2, -1.0));
    show("jn(2,0)", jn(2, 0.0));
    show("jn(2,inf)", jn(2, HUGE_VAL));
    show("jn(2,nan)", jn(2, NAN));
    show("jn(200,1)", jn(200, 1.0));
    show("y0(1)", y0(1.0));
    show("y0(0)", y0(0.0));
    show("y0(-1)", y0(-1.0));
    show("y0(inf)", y0(HUGE_VAL));
    show("y0(nan)", y0(NAN));
    show("y1(1)", y1(1.0));
    show("y1(0)", y1(0.0));
    show("y1(-1)", y1(-1.0));
    show("y1(inf)", y1(HUGE_VAL));
    show("y1(nan)", y1(NAN));
    show("yn(2,1)", yn(2, 1.0));
    show("yn(0,1)", yn(0, 1.0));
    show("yn(1,1)", yn(1, 1.0));
    show("yn(-1,1)", yn(-1, 1.0));
    show("yn(3,2.5)", yn(3, 2.5));
    show("yn(-3,2.5)", yn(-3, 2.5));
    show("yn(-2,1)", yn(-2, 1.0));
    show("yn(2,0)", yn(2, 0.0));
    show("yn(-3,0)", yn(-3, 0.0));
    show("yn(2,-1)", yn(2, -1.0));
    show("yn(2,inf)", yn(2, HUGE_VAL));
    show("yn(2,nan)", yn(2, NAN));
    show("yn(200,1)", yn(200, 1.0));
    /* A tiny x: the first terms alone, a jn below the subnormals and a y1 above the finite. */
    show("jn(12,2^-110)", jn(12, 0x1p-110));
    show("y1(DBL_MIN/1024)", y1(DBL_MIN / 1024));
    /* The float forms' own edges. */
    show("j0f(0)", j0f(0.0f));
    show("j0f(-1)", j0f(-1.0f));
    show("j0f(inf)", j0f(HUGE_VALF));
    show("j0f(nan)", j0f(NAN));
    show("j1f(0)", j1f(0.0f));
    show("j1f(nan)", j1f(NAN));
    show("jnf(0,1)", jnf(0, 1.0f));
    show("jnf(-1,1)", jnf(-1, 1.0f));
    show("jnf(2,0)", jnf(2, 0.0f));
    show("jnf(2,nan)", jnf(2, NAN));
    show("jnf(60,1)", jnf(60, 1.0f));
    show("y0f(0)", y0f(0.0f));
    show("y0f(-1)", y0f(-1.0f));
    show("y0f(inf)", y0f(HUGE_VALF));
    show("y0f(nan)", y0f(NAN));
    show("y1f(0)", y1f(0.0f));
    show("y1f(-1)", y1f(-1.0f));
    show("y1f(inf)", y1f(HUGE_VALF));
    show("y1f(nan)", y1f(NAN));
    show("y1f(2^-140)", y1f(0x1p-140f));
    show("ynf(0,1)", ynf(0, 1.0f));
    show("ynf(-1,1)", ynf(-1, 1.0f));
    show("ynf(2,0)", ynf(2, 0.0f));
    show("ynf(2,-1)", ynf(2, -1.0f));
    show("ynf(2,nan)", ynf(2, NAN));
    show("ynf(60,1)", ynf(60, 1.0f));
    show("j1f(inf)", j1f(HUGE_VALF));
    show("ynf(2,inf)", ynf(2, HUGE_VALF));
    /* Too small even for the scaling to bring back. */
    show("jn(1000,1)", jn(1000, 1.0));
    return 0;
}
