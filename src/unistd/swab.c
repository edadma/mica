/* swab: copies nbytes bytes from src to dest, exchanging each pair of adjacent bytes (POSIX.1-2024).
   An odd nbytes copies and exchanges nbytes - 1 and leaves the last byte of dest alone, which POSIX
   leaves unspecified; a negative nbytes or 0 does nothing. */
#include <unistd.h>

void swab(const void *restrict src, void *restrict dest, ssize_t nbytes)
{
    const unsigned char *s = src;
    unsigned char *d = dest;
    unsigned char a, b;

    while (nbytes > 1) {
        a = s[0];
        b = s[1];
        d[0] = b;
        d[1] = a;
        s += 2;
        d += 2;
        nbytes -= 2;
    }
}
