/* tgmath.h's trigonometric macros and their inverses on real arguments (C17 §7.25p4): each of a
   float, a double, a long double and an int chooses its function. */
#include <tgmath.h>
#include "tg_prelude.h"

int main(void)
{
    TG_R1(acos, 0.5, 1);
    TG_R1(asin, 0.5, 1);
    TG_R1(atan, 0.5, 1);
    TG_R1(cos, 0.5, 1);
    TG_R1(sin, 0.5, 1);
    TG_R1(tan, 0.5, 1);
    return 0;
}
