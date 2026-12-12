/* tgmath.h's copysign, fdim, fmax, fmin and nextafter on real arguments (C17 §7.25p3, p5): of every
   pair of a float, a double, a long double and an int, two floats alone choose the f function, a
   long double on either side the l function, and the rest double's. */
#include <tgmath.h>
#include "tg_prelude.h"

int main(void)
{
    TG_R2(copysign, 1.5, -2.5, 1, -2);
    TG_R2(fdim, 2.5, 1.5, 3, 1);
    TG_R2(fmax, 1.5, 2.5, 1, 2);
    TG_R2(fmin, 1.5, 2.5, 1, 2);
    TG_R2(nextafter, 1.5, 2.5, 1, 2);
    return 0;
}
