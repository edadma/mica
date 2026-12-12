/* tests/posix_math/pmath_besself_values_and_errors.c on the host: a copy of it, kept the same
   as it. */
/* The float forms of the Bessel functions, j0f … ynf (not POSIX's; README.md § Bessel functions), at
   their own edges, as pmath_bessel_values_and_errors.c has the double ones' — a program of its own,
   since the two sets together do not fit a 64 KB machine: zero, an infinity, a NaN, the second kind's
   pole (-HUGE_VALF, ERANGE) and domain error (NaN, EDOM), a ynf too great and a y1f of a subnormal
   (-HUGE_VALF, ERANGE), a jnf too small (0, ERANGE). Each line is the call, its value and errno after
   it (0 where none is set). */
#include <math.h>
#include <errno.h>
#include <stdio.h>

static void show(const char *call, float v)
{
    if (v != v)
        printf("%s nan %d\n", call, errno);
    else
        printf("%s %.4f %d\n", call, (double)v, errno);
    errno = 0;
}

int main(void)
{
    errno = 0;
    show("j0f(0)", j0f(0.0f));
    show("j0f(-1)", j0f(-1.0f));
    show("j0f(inf)", j0f(HUGE_VALF));
    show("j0f(nan)", j0f(NAN));
    show("j1f(0)", j1f(0.0f));
    show("j1f(inf)", j1f(HUGE_VALF));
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
    show("ynf(2,inf)", ynf(2, HUGE_VALF));
    show("ynf(2,nan)", ynf(2, NAN));
    show("ynf(60,1)", ynf(60, 1.0f));
    return 0;
}
