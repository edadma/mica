/* tgmath.h's pow, atan2, hypot, fmod and remainder on real arguments (C17 §7.25p3–p5): of every
   pair of a float, a double, a long double and an int, two floats alone choose the f function, a
   long double on either side the l function, and the rest — an int beside a float among them —
   double's. */
#include <tgmath.h>
#include "tg_prelude.h"

int main(void)
{
    TG_R2(pow, 1.5, 2.5, 2, 3);
    TG_R2(atan2, 0.5, 1.5, 1, 2);
    TG_R2(hypot, 1.5, 2.5, 3, 4);
    TG_R2(fmod, 5.5, 1.5, 7, 3);
    TG_R2(remainder, 5.5, 1.5, 7, 3);
    return 0;
}
