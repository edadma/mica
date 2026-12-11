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

/* Whether a and b are the same value as cx_part shows it: equal with equal signs, or both NaN. */
static inline int cx_same(double a, double b)
{
    if (isnan(a) || isnan(b))
        return isnan(a) && isnan(b);
    return a == b && signbit(a) == signbit(b);
}

/* One function's three forms on one line: the double's value, then `f` and the float's where it is
   not the double's rounded to float, and `l` and the long double's where it is not the double's. */
static inline void cx_dfl(const char *label, double complex d, float complex f, long double complex l)
{
    printf("%s", label);
    cx_part(creal(d), 17);
    cx_part(cimag(d), 17);
    if (!cx_same(crealf(f), (float)creal(d)) || !cx_same(cimagf(f), (float)cimag(d))) {
        printf("  f");
        cx_part(crealf(f), 9);
        cx_part(cimagf(f), 9);
    }
    if (!cx_same((double)creall(l), creal(d)) || !cx_same((double)cimagl(l), cimag(d))) {
        printf("  l");
        cx_part((double)creall(l), 17);
        cx_part((double)cimagl(l), 17);
    }
    printf("\n");
}

/* cx_dfl for a real result. */
static inline void cx_rdfl(const char *label, double d, float f, long double l)
{
    printf("%s", label);
    cx_part(d, 17);
    if (!cx_same(f, (float)d)) {
        printf("  f");
        cx_part(f, 9);
    }
    if (!cx_same((double)l, d)) {
        printf("  l");
        cx_part((double)l, 17);
    }
    printf("\n");
}
