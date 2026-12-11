/* complex/'s helpers: each prints a complex value's parts on a line after a label — a NaN as nan
   whatever its sign (Annex G leaves NaNs' signs unspecified), a zero as 0 or -0, an infinity as inf or
   -inf, anything else as printf's %.17g (a double's) or %.9g (a float's), which name the value
   exactly. */
#include <complex.h>
#include <math.h>
#include <stdio.h>

static inline void cx_part(double v, int digits)
{
    if (isnan(v))
        printf(" nan");
    else if (v == 0)
        printf(signbit(v) ? " -0" : " 0");
    else if (isinf(v))
        printf(v < 0 ? " -inf" : " inf");
    else
        printf(" %.*g", digits, v);
}

static inline void cx_d(const char *label, double complex z)
{
    printf("%s", label);
    cx_part(creal(z), 17);
    cx_part(cimag(z), 17);
    printf("\n");
}

static inline void cx_f(const char *label, float complex z)
{
    printf("%s", label);
    cx_part(crealf(z), 9);
    cx_part(cimagf(z), 9);
    printf("\n");
}

static inline void cx_l(const char *label, long double complex z)
{
    printf("%s", label);
    cx_part((double)creall(z), 17);
    cx_part((double)cimagl(z), 17);
    printf("\n");
}

static inline void cx_r(const char *label, double v)
{
    printf("%s", label);
    cx_part(v, 17);
    printf("\n");
}
