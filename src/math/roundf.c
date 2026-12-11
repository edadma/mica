/* roundf: round of the float x, on its own bits by __yalibc_integralf (C99 §7.12.9.6). */
#include <math.h>
#include "__math.h"

float roundf(float x)
{
    return __yalibc_integralf(x, 3);
}
