/* nearbyintf: rintf without the inexact exception; there is no floating-point environment for rintf
   to raise anything in, so this is rintf. */
#include <math.h>

float nearbyintf(float x)
{
    return rintf(x);
}
