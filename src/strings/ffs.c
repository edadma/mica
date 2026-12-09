/* ffs: the place of the least significant bit set in i, counting from 1, or 0 when i is 0
   (POSIX.1-2024 ffs). */
#include <strings.h>

int ffs(int i)
{
    unsigned u = (unsigned)i;
    int n = 1;

    if (!u)
        return 0;
    while (!(u & 1u)) {
        u >>= 1;
        n++;
    }
    return n;
}
