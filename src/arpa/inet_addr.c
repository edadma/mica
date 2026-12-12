/* inet_addr: the AF_INET address the whole of cp writes, in network byte order, or (in_addr_t)(-1)
   when cp is not one (POSIX.1-2024 inet_addr, docs/libc.md § Internet addresses) — which is also
   what 255.255.255.255 answers. cp is one to four numbers separated by '.', each written as C writes
   an integer: hexadecimal after 0x or 0X, octal after any other leading 0, decimal otherwise. Every
   number but the last is one byte, from the left; the last fills the bytes that remain — one of
   four numbers, two of three, three of two, all four when it stands alone — and a number too great
   for its bytes makes cp no address. */
#include <arpa/inet.h>
#include <string.h>

in_addr_t inet_addr(const char *cp)
{
    uint32_t part[4], v;
    unsigned char b[4];
    in_addr_t a;
    int n = 0, i;

    for (;;) {
        unsigned base = 10;
        int digits = 0;

        if (*cp == '0') {
            if (cp[1] == 'x' || cp[1] == 'X') {
                base = 16;
                cp += 2;
            } else {
                base = 8;
                cp++;
                digits = 1;
            }
        }
        for (v = 0;; cp++, digits++) {
            char c = *cp;
            unsigned d;

            if (c >= '0' && c <= '9')
                d = (unsigned)(c - '0');
            else if (c >= 'a' && c <= 'f')
                d = (unsigned)(c - 'a') + 10;
            else if (c >= 'A' && c <= 'F')
                d = (unsigned)(c - 'A') + 10;
            else
                break;
            if (d >= base || v > (0xFFFFFFFFUL - d) / base)
                return (in_addr_t)-1;
            v = v * base + d;
        }
        if (!digits)
            return (in_addr_t)-1;
        part[n++] = v;
        if (*cp != '.')
            break;
        if (n == 4)
            return (in_addr_t)-1;
        cp++;
    }
    if (*cp)
        return (in_addr_t)-1;
    for (i = 0; i < n - 1; i++) {
        if (part[i] > 255)
            return (in_addr_t)-1;
        b[i] = (unsigned char)part[i];
    }
    v = part[n - 1];
    if (n > 1 && v >> (8 * (5 - n)))
        return (in_addr_t)-1;
    for (i = 3; i >= n - 1; i--) {
        b[i] = (unsigned char)(v & 0xFF);
        v >>= 8;
    }
    memcpy(&a, b, 4);
    return a;
}
