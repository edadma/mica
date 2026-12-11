/* drand48: erand48 over the generator's own X (POSIX.1-2024 drand48). */
#include <stdlib.h>
#include "__rand48.h"

double drand48(void)
{
    return erand48(__yalibc_rand48_x);
}
