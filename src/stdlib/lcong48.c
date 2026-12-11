/* lcong48: the generator's X, multiplier and addend set from param — X from param[0..2] and the
   multiplier from param[3..5], each the least significant short first, and the addend param[6] — for
   every function of the family until srand48 or seed48 (POSIX.1-2024 lcong48). */
#include <stdlib.h>
#include "__rand48.h"

void lcong48(unsigned short param[7])
{
    int i;

    for (i = 0; i < 3; i++) {
        __yalibc_rand48_x[i] = param[i];
        __yalibc_rand48_a[i] = param[i + 3];
    }
    __yalibc_rand48_c = param[6];
}
