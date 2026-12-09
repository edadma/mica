// `inet_ntop` of AF_INET writes d.d.d.d; of AF_INET6 as RFC 5952 recommends — lowercase, no leading
// zeros, the longest run of two or more zero groups as "::" and of two runs as long the first, a single
// zero group as 0, an IPv4-mapped address in its mixed form; when the text and its NUL do not fit it
// answers a null pointer with ENOSPC and writes nothing — exactly fitting and one byte short — and of an
// unknown family EAFNOSUPPORT (POSIX.1-2024 inet_ntop, RFC 5952 §4-5).
#include "test.h"
#include "posix_prelude.h"
#include <arpa/inet.h>
static char t[INET6_ADDRSTRLEN];
static void n6(const char *s) { unsigned char a[16]; inet_pton(AF_INET6, s, a); pt(inet_ntop(AF_INET6, a, t, sizeof t)); }
int main(void) {
    unsigned char a4[4] = { 192, 168, 1, 255 }, z4[4] = { 0, 0, 0, 0 }, f4[4] = { 255, 255, 255, 255 };
    unsigned char x6[16];
    pt(inet_ntop(AF_INET, a4, t, sizeof t)); pt(inet_ntop(AF_INET, z4, t, sizeof t)); pt(inet_ntop(AF_INET, f4, t, 16));
    t[0] = 'Q'; errno = 0; pd(inet_ntop(AF_INET, f4, t, 15) == NULL); pd(errno == ENOSPC); pd(t[0]);
    errno = 0; pd(inet_ntop(AF_INET, f4, t, 0) == NULL); pd(errno == ENOSPC); nl();
    n6("::"); n6("::1"); n6("2001:db8::1"); n6("2001:db8:0:0:1:0:0:1"); n6("2001:db8:0:1:1:1:1:1"); nl();
    n6("2001:0:0:1:0:0:0:1"); n6("1:0:0:0:0:0:0:0"); n6("::ffff:192.0.2.1"); n6("::ffff:0:0"); n6("::fffe:1.2.3.4"); nl();
    n6("1:2:3:4:5:6:7:8"); n6("0001:00A0:0:0:0:0:0:BCDE"); n6("1:0:2:0:3:0:4:0"); n6("0:0:1:0:0:0:1:0"); nl();
    inet_pton(AF_INET6, "ABCD:EF01:2345:6789:ABCD:EF01:2345:6789", x6); pt(inet_ntop(AF_INET6, x6, t, 40));
    t[0] = 'Q'; errno = 0; pd(inet_ntop(AF_INET6, x6, t, 39) == NULL); pd(errno == ENOSPC); pd(t[0]);
    errno = 0; pd(inet_ntop(7, x6, t, sizeof t) == NULL); pd(errno == EAFNOSUPPORT); nl();
    return 0;
}
