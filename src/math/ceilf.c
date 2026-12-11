/* ceilf: ceil of the float x, on its own bits by __yalibc_integralf (C99 §7.12.9.1). */
#include <math.h>
#include "__math.h"

float ceilf(float x)
{
    return __yalibc_integralf(x, 2);
}
