/* truncf: trunc of the float x, on its own bits by __yalibc_integralf (C99 §7.12.9.8). */
#include <math.h>
#include "__math.h"

float truncf(float x)
{
    return __yalibc_integralf(x, 0);
}
