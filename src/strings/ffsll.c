/* ffsll: ffs over a long long (POSIX.1-2024 ffsll). */
#include <strings.h>

int ffsll(long long i)
{
    unsigned long long u = (unsigned long long)i;
    int n = 1;

    if (!u)
        return 0;
    while (!(u & 1ull)) {
        u >>= 1;
        n++;
    }
    return n;
}
