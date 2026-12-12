/* fesetround: establishes the rounding direction round (C17 §7.6.3.2): 0 where it was established,
   which FE_TONEAREST, the only direction, always is; any other value is refused (1) and the direction
   stays to nearest. */
#include <fenv.h>

int fesetround(int round)
{
    return round != FE_TONEAREST;
}
