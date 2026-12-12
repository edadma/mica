/* tgmath.h's hyperbolic macros and their inverses on real arguments (C17 §7.25p4): each of a float,
   a double, a long double and an int chooses its function. */
#include <tgmath.h>
#include "tg_prelude.h"

int main(void)
{
    TG_R1(acosh, 1.5, 2);
    TG_R1(asinh, 0.5, 1);
    TG_R1(atanh, 0.5, 0);
    TG_R1(cosh, 0.5, 1);
    TG_R1(sinh, 0.5, 1);
    TG_R1(tanh, 0.5, 1);
    return 0;
}
