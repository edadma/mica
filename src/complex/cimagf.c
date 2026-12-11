/* cimagf (C11 §7.3.9.2): the imaginary part, the second of the two the value is an array of
   (§6.2.5p13). */
#include <complex.h>

float cimagf(float complex z)
{
    return ((const float *)&z)[1];
}
