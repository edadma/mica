/* a64l: the 32-bit value the radix-64 string s writes, its least significant digit first: '.' is 0,
   '/' 1, '0' to '9' 2 to 11, 'A' to 'Z' 12 to 37 and 'a' to 'z' 38 to 63 (POSIX.1-2024 a64l). At
   most six characters are read, and reading stops at the first that is no digit, the string's end
   among them, so an empty string is 0. The 32 bits are answered as a signed value, sign-extended
   where long is wider. */
#include <stdlib.h>

long a64l(const char *s)
{
    unsigned long v = 0;
    int shift;

    for (shift = 0; shift < 36; shift += 6) {
        unsigned char c = (unsigned char)*s++;
        unsigned d;

        if (c == '.' || c == '/')
            d = c - '.';
        else if (c >= '0' && c <= '9')
            d = c - '0' + 2;
        else if (c >= 'A' && c <= 'Z')
            d = c - 'A' + 12;
        else if (c >= 'a' && c <= 'z')
            d = c - 'a' + 38;
        else
            break;
        v |= (unsigned long)d << shift;
    }
    v &= 0xFFFFFFFFUL;
    if (v & 0x80000000UL)
        return -(long)(0xFFFFFFFFUL - v) - 1;
    return (long)v;
}
