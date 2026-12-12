/* tgmath.h's exponential macros, log, sqrt and fabs on real arguments (C17 §7.25p4, p5): each of a
   float, a double, a long double and an int chooses its function. */
#include <tgmath.h>
#include "tg_prelude.h"

int main(void)
{
    TG_R1(exp, 0.5, 1);
    TG_R1(log, 1.5, 2);
    TG_R1(sqrt, 1.5, 2);
    TG_R1(fabs, -1.5, -2);
    TG_R1(exp2, 0.5, 3);
    TG_R1(expm1, 0.5, 1);
    return 0;
}
