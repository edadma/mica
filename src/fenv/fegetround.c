/* fegetround: the current rounding direction (C17 §7.6.3.1), always FE_TONEAREST, the only one. */
#include <fenv.h>

int fegetround(void)
{
    return FE_TONEAREST;
}
