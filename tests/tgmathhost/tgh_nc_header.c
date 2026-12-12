/* tgmath.h for a compiler that defines __STDC_NO_COMPLEX__ (C17 §6.10.8.3): complex.h is not
   included, so none of its names is taken, the five macros with a complex function alone are not
   defined, and the others choose among the real functions. */
#define __STDC_NO_COMPLEX__ 1
#include <tgmath.h>

#if defined _COMPLEX_H || defined complex || defined I || defined _Complex_I || defined CMPLX
#error "complex.h was included"
#endif
#if defined carg || defined cimag || defined conj || defined cproj || defined creal
#error "a complex macro is defined"
#endif

#include "tg_prelude.h"

/* The names are the program's own. */
static int complex = 1, I = 2;

static inline int creal(int z)
{
    return z + 1;
}

static inline int conj(int z)
{
    return z + 2;
}

int main(void)
{
    float f = 4.0f; long double l = 4.0L;

    tg_s("no complex ");
    putchar(TG_TY(sqrt(f))); putchar(TG_TY(sqrt(4))); putchar(TG_TY(sqrt(l))); putchar(TG_TY(pow(f, f)));
    putchar(TG_TY(pow(f, 2))); putchar(TG_TY(fma(f, f, l))); putchar(TG_TY(fabs(f))); putchar(TG_TY(creal(f)));
    tg_ok(sqrt(f) == 2.0f);
    tg_ok(pow(f, 2) == 16.0);
    tg_ok(fabs(-l) == 4.0L);
    tg_ok(complex + I == 3);
    tg_ok(creal(1) == 2 && conj(1) == 3);
    tg_end(0, 0);
    return 0;
}
