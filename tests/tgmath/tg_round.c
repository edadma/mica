/* tgmath.h's rounding macros and ilogb on real arguments (C17 §7.25p5): each of a float, a double, a
   long double and an int chooses its function. lrint, lround, llrint, llround and ilogb return the
   same type whatever they are given, so their letters show the return type alone; that an integer
   chooses double's function, not float's, shows in a value a float cannot hold. */
#include <tgmath.h>
#include "tg_prelude.h"

int main(void)
{
    long big = 16777217L; /* 2^24 + 1: a double's where double is binary64, 2^24 as a float */

    TG_R1(ceil, 1.5, 2);
    TG_R1(floor, 1.5, 2);
    TG_R1(trunc, -1.5, -2);
    TG_R1(round, 2.5, 3);
    TG_R1(rint, 2.5, 3);
    TG_R1(nearbyint, 3.5, 3);
    TG_R1(lrint, 2.5, 3);
    TG_R1(lround, 2.5, 3);
    TG_R1(llrint, 3.5, 3);
    TG_R1(llround, -2.5, -3);
    TG_R1(ilogb, 12.5, 100);

    tg_s("an integer is a double");
    if (sizeof(double) > sizeof(float)) {
        tg_ok(lrint(big) == big);
        tg_ok(lround(big) == big);
        tg_ok(llrint(big) == big);
        tg_ok(llround(big) == big);
        tg_ok(ceil(big) == 16777217.0);
        tg_ok(floor(big) == 16777217.0);
        tg_ok(trunc(big) == 16777217.0);
        tg_ok(round(big) == 16777217.0);
        tg_ok(rint(big) == 16777217.0);
        tg_ok(nearbyint(big) == 16777217.0);
        tg_ok(lrintf(big) == big - 1);
    }
    tg_ok(ilogb(big) == 24);
    tg_end(0, 0);
    return 0;
}
