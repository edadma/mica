/* lrand48: nrand48 over the generator's own X (POSIX.1-2024 lrand48). */
#include <stdlib.h>
#include "__rand48.h"

long lrand48(void)
{
    return nrand48(__yalibc_rand48_x);
}
