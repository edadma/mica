/* nearbyint: rint without the inexact exception; there is no floating-point environment for rint to
   raise anything in, so this is rint. */
#include <math.h>

double nearbyint(double x)
{
    return rint(x);
}
