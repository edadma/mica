/* tgmath.h's logarithm macros and cbrt on real arguments (C17 §7.25p5): each of a float, a double, a
   long double and an int chooses its function. */
#include <tgmath.h>
#include "tg_prelude.h"

int main(void)
{
    TG_R1(log10, 1.5, 2);
    TG_R1(log1p, 0.5, 1);
    TG_R1(log2, 1.5, 3);
    TG_R1(logb, 1.5, 5);
    TG_R1(cbrt, 1.5, 2);
    return 0;
}
