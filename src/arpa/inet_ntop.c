/* inet_ntop: the address at src, in network byte order, written at dst as text with its NUL, when they
   fit in size bytes (POSIX.1-2024 inet_ntop, docs/libc.md § Internet addresses). AF_INET is written
   d.d.d.d in decimal. AF_INET6 is written as RFC 5952 recommends: each group in lowercase hexadecimal
   without leading zeros, the longest run of two or more zero groups — the first of the longest — as
   "::", and an IPv4-mapped address, ::ffff:0:0/96, as ::ffff:d.d.d.d. Answers dst, or NULL with errno
   ENOSPC when the text does not fit, or EAFNOSUPPORT for any other af. */
#include <arpa/inet.h>
#include <errno.h>
#include <string.h>

/* Writes the decimal digits of v, below 256, at t; answers the end. */
static char *decimal(char *t, unsigned v)
{
    if (v >= 100)
        *t++ = (char)('0' + v / 100);
    if (v >= 10)
        *t++ = (char)('0' + v / 10 % 10);
    *t++ = (char)('0' + v % 10);
    return t;
}

/* Writes the AF_INET address at b at t; answers the end. */
static char *ntop4(char *t, const unsigned char *b)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (i)
            *t++ = '.';
        t = decimal(t, b[i]);
    }
    return t;
}

/* Writes the AF_INET6 address at b at t; answers the end. */
static char *ntop6(char *t, const unsigned char *b)
{
    unsigned g[8];
    int i, run = -1, most = 1, k;

    for (i = 0; i < 8; i++)
        g[i] = (unsigned)b[2 * i] << 8 | b[2 * i + 1];
    for (i = 0; i < 8; i += k + 1)
        for (k = 0; i + k < 8 && !g[i + k]; k++)
            if (k + 1 > most) {
                most = k + 1;
                run = i;
            }
    if (run == 0 && most == 5 && g[5] == 0xFFFF) {
        memcpy(t, "::ffff:", 7);
        return ntop4(t + 7, b + 12);
    }
    for (i = 0; i < 8; i++) {
        if (i == run) {
            *t++ = ':';
            *t++ = ':';
            i += most - 1;
            continue;
        }
        if (i && i != run + most)
            *t++ = ':';
        for (k = 12; k > 0 && !(g[i] >> k); k -= 4)
            ;
        for (; k >= 0; k -= 4)
            *t++ = "0123456789abcdef"[g[i] >> k & 15];
    }
    return t;
}

const char *inet_ntop(int af, const void *restrict src, char *restrict dst, socklen_t size)
{
    char t[INET6_ADDRSTRLEN], *end;

    if (af == AF_INET)
        end = ntop4(t, src);
    else if (af == AF_INET6)
        end = ntop6(t, src);
    else {
        errno = EAFNOSUPPORT;
        return NULL;
    }
    *end++ = '\0';
    if ((socklen_t)(end - t) > size) {
        errno = ENOSPC;
        return NULL;
    }
    return memcpy(dst, t, (size_t)(end - t));
}
