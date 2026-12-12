/* ldexpf: x times 2 to the n; FLT_RADIX is 2, so this is scalbnf. */
#include <math.h>

float ldexpf(float x, int n)
{
    return scalbnf(x, n);
}
