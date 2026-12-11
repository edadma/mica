/* mrand48: jrand48 over the generator's own X (POSIX.1-2024 mrand48). */
#include <stdlib.h>
#include "__rand48.h"

long mrand48(void)
{
    return jrand48(__yalibc_rand48_x);
}
