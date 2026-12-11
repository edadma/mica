/* crealf (C11 §7.3.9.6): the real part, the first of the two the value is an array of (§6.2.5p13). */
#include <complex.h>

float crealf(float complex z)
{
    return ((const float *)&z)[0];
}
