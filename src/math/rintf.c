/* rintf: rint of the float x, on its own bits by __yalibc_integralf (C99 §7.12.9.4); nearbyintf is the
   same function. */
#include <math.h>
#include "__math.h"

float rintf(float x)
{
    return __yalibc_integralf(x, 4);
}
