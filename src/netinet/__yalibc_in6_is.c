/* __yalibc_in6_is: the IN6_IS_ADDR_ tests of netinet/in.h (POSIX.1-2024, with the address ranges of
   RFC 4291 and RFC 3493): whether the AF_INET6 address at a is unspecified (::), the loopback (::1),
   multicast (ff00::/8), link-local unicast (fe80::/10), site-local unicast (fec0::/10), IPv4-mapped
   (::ffff:0:0/96), IPv4-compatible (::/96 but :: and ::1), or a multicast address of node-local,
   link-local, site-local, organization-local or global scope (ff0s::/16 with the scope s 1, 2, 5, 8
   or 14). */
#include <netinet/in.h>

/* The scope of each multicast test, from __YALIBC_IN6_MC_NODELOCAL on. */
static const unsigned char scopes[] = { 1, 2, 5, 8, 14 };

int __yalibc_in6_is(const struct in6_addr *a, int what)
{
    const uint8_t *b = a->s6_addr;
    int zeros = 0;

    while (zeros < 16 && !b[zeros])
        zeros++;
    switch (what) {
    case __YALIBC_IN6_UNSPECIFIED:
        return zeros == 16;
    case __YALIBC_IN6_LOOPBACK:
        return zeros == 15 && b[15] == 1;
    case __YALIBC_IN6_MULTICAST:
        return b[0] == 0xFF;
    case __YALIBC_IN6_LINKLOCAL:
        return b[0] == 0xFE && (b[1] & 0xC0) == 0x80;
    case __YALIBC_IN6_SITELOCAL:
        return b[0] == 0xFE && (b[1] & 0xC0) == 0xC0;
    case __YALIBC_IN6_V4MAPPED:
        return zeros == 10 && b[10] == 0xFF && b[11] == 0xFF;
    case __YALIBC_IN6_V4COMPAT:
        return zeros >= 12 && zeros < 15 + (b[15] > 1);
    default:
        return b[0] == 0xFF && (b[1] & 15) == scopes[what - __YALIBC_IN6_MC_NODELOCAL];
    }
}
