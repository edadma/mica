// `inet_pton` of AF_INET6: eight groups of one to four hexadecimal digits, either case; one "::" for
// one or more zero groups, at the start, the middle or the end, or the whole address; the last 32 bits
// as an AF_INET address, with or without "::" (POSIX.1-2024 inet_pton, RFC 4291 §2.2).
#include "test.h"
#include "posix_prelude.h"
#include <arpa/inet.h>
static unsigned char a[16];
static void v6(const char *s) { memset(a, 0xAA, 16); pd(inet_pton(AF_INET6, s, a)); if (a[0] != 0xAA) pm(a, 16); }
int main(void) {
    v6("::"); v6("::1"); v6("1::"); v6("2001:db8::8a2e:370:7334"); v6("2001:0DB8:0000:0000:0000:0000:1428:57aB");
    v6("1:2:3:4:5:6:7:8"); v6("::ffff:192.0.2.1"); v6("1:2:3:4:5:6:1.2.3.4"); v6("::1.2.3.4"); v6("1:2:3:4:5:6:7::");
    v6("::2:3:4:5:6:7:8"); v6("fFfF::0"); nl();
    return 0;
}
