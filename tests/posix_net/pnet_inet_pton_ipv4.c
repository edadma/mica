// `inet_pton` of AF_INET: exactly four parts of one to three decimal digits, each at most 255, leading
// zeros allowed and read as decimal; every other text answers 0 and leaves dst alone — 256, three or
// five parts, an empty part, four digits, blanks, hexadecimal, a sign; an unknown family answers -1 with
// EAFNOSUPPORT (POSIX.1-2024 inet_pton).
#include "test.h"
#include "posix_prelude.h"
#include <arpa/inet.h>
static unsigned char a[4];
static void v4(const char *s) { memset(a, 0xAA, 4); pd(inet_pton(AF_INET, s, a)); if (a[0] != 0xAA) pm(a, 4); }
int main(void) {
    v4("192.168.1.255"); v4("0.0.0.0"); v4("255.255.255.255"); v4("001.010.000.255"); v4("1.2.3.04");
    v4("256.1.1.1"); v4("1.2.3.256"); v4("1.2.3"); v4("1.2.3.4.5"); v4("1.2.3."); v4(".1.2.3"); v4("1..2.3");
    v4("0001.2.3.4"); v4("1.2.3.4 "); v4(" 1.2.3.4"); v4(""); v4("0x1.2.3.4"); v4("1.2.3.-4"); v4("a.b.c.d"); v4("+1.2.3.4"); nl();
    errno = 0; pd(inet_pton(99, "1.2.3.4", a)); pd(errno == EAFNOSUPPORT); nl();
    return 0;
}
