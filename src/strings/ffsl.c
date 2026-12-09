/* ffsl: ffs over a long (POSIX.1-2024 ffsl). */
#include <strings.h>

int ffsl(long i)
{
    unsigned long u = (unsigned long)i;
    int n = 1;

    if (!u)
        return 0;
    while (!(u & 1ul)) {
        u >>= 1;
        n++;
    }
    return n;
}
