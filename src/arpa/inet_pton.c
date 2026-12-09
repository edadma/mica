/* inet_pton: the text address src, as af says, stored at dst in network byte order — 4 bytes for
   AF_INET, 16 for AF_INET6 — only when the whole of src is an address (POSIX.1-2024 inet_pton,
   docs/libc.md § Internet addresses). AF_INET takes exactly ddd.ddd.ddd.ddd, each ddd one to three
   decimal digits, leading zeros allowed, at most 255. AF_INET6 takes eight groups of one to four
   hexadecimal digits of either case, separated by colons; one "::" anywhere stands for one or more
   groups of zeros; and the last two groups may be written as an AF_INET address. Answers 1, 0 when
   src is not an address of the family, or -1 with errno EAFNOSUPPORT for any other af. */
#include <arpa/inet.h>
#include <errno.h>
#include <string.h>

/* An AF_INET address that runs to the end of s, stored at out; answers 1, or 0 when s is not one. */
static int pton4(const char *s, unsigned char *out)
{
    unsigned char b[4];
    int part;

    for (part = 0; part < 4; part++) {
        unsigned v = 0;
        int d = 0;

        while (*s >= '0' && *s <= '9') {
            if (++d > 3)
                return 0;
            v = v * 10 + (unsigned)(*s++ - '0');
        }
        if (!d || v > 255)
            return 0;
        b[part] = (unsigned char)v;
        if (part < 3 && *s++ != '.')
            return 0;
    }
    if (*s)
        return 0;
    memcpy(out, b, 4);
    return 1;
}

/* The value of the hexadecimal digit c, or -1. */
static int hex(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

/* An AF_INET6 address that runs to the end of s, stored at out; answers 1, or 0 when s is not one.
   The groups go into a as they come, the gap "::" left is the place of the group after it, and at the
   end the groups after the gap are moved to the end and the gap filled with zeros. */
static int pton6(const char *s, unsigned char *out)
{
    unsigned char a[16];
    int i = 0, gap = -1, n;

    if (*s == ':') {
        if (s[1] != ':')
            return 0;
        s += 2;
        gap = 0;
    }
    /* After a leading "::" that is the whole address there is no group to read. */
    while (gap < 0 || *s) {
        const char *start = s;
        unsigned v = 0;
        int d = 0, h;

        while ((h = hex(*s)) >= 0) {
            v = v << 4 | (unsigned)h;
            d++;
            s++;
        }
        if (*s == '.') {
            if (i > 6 || !pton4(start, a + 2 * i))
                return 0;
            i += 2;
            break;
        }
        if (!d || d > 4 || i == 8)
            return 0;
        a[2 * i] = (unsigned char)(v >> 8);
        a[2 * i + 1] = (unsigned char)v;
        i++;
        if (!*s)
            break;
        if (*s++ != ':' || !*s)
            return 0;
        if (*s == ':') {
            if (gap >= 0)
                return 0;
            gap = i;
            if (!*++s)
                break;
        }
    }
    if (gap < 0) {
        if (i != 8)
            return 0;
    } else {
        if (i == 8)
            return 0;
        n = 2 * (i - gap);
        memmove(a + 16 - n, a + 2 * gap, (size_t)n);
        memset(a + 2 * gap, 0, (size_t)(16 - n - 2 * gap));
    }
    memcpy(out, a, 16);
    return 1;
}

int inet_pton(int af, const char *restrict src, void *restrict dst)
{
    if (af == AF_INET)
        return pton4(src, dst);
    if (af == AF_INET6)
        return pton6(src, dst);
    errno = EAFNOSUPPORT;
    return -1;
}
