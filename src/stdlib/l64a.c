/* l64a: the low 32 bits of value written in radix 64 as a64l reads it, the least significant digit
   first and no digit after the last that is not zero, so 0 is the empty string and no string is
   longer than six characters (POSIX.1-2024 l64a). A negative value is written as its 32 bits, which
   a64l gives back. The string is in a buffer of the function's own, written again by each call. */
#include <stdlib.h>

char *l64a(long value)
{
    static char buf[7];
    unsigned long v = (unsigned long)value & 0xFFFFFFFFUL;
    char *p = buf;

    for (; v; v >>= 6) {
        unsigned d = (unsigned)(v & 63);

        *p++ = (char)(d < 2 ? '.' + d : d < 12 ? '0' + d - 2 : d < 38 ? 'A' + d - 12 : 'a' + d - 38);
    }
    *p = 0;
    return buf;
}
