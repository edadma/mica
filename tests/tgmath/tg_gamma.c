/* tgmath.h's error and gamma macros on real arguments (C17 §7.25p5): each of a float, a double, a
   long double and an int chooses its function. */
#include <tgmath.h>
#include "tg_prelude.h"

int main(void)
{
    TG_R1(erf, 0.5, 1);
    TG_R1(erfc, 0.5, 1);
    TG_R1(lgamma, 1.5, 3);
    TG_R1(tgamma, 1.5, 3);
    return 0;
}
