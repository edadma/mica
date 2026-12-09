// What `inet_pton` of AF_INET6 refuses, answering 0 and leaving dst alone: ":::", "::" twice, nine
// groups or seven without "::", five digits, eight groups with "::", a lone colon at either end, a
// character that is no digit, an AF_INET address too late or not last or wrong, an AF_INET address
// alone, and the empty text (POSIX.1-2024 inet_pton).
#include "test.h"
#include "posix_prelude.h"
#include <arpa/inet.h>
static unsigned char a[16];
static void v6(const char *s) { memset(a, 0xAA, 16); pd(inet_pton(AF_INET6, s, a)); if (a[0] != 0xAA) pm(a, 16); }
int main(void) {
    v6(":::"); v6("1::2::3"); v6("::1::"); v6("1:2:3:4:5:6:7:8:9"); v6("1:2:3:4:5:6:7"); v6("12345::"); v6("1:2:3:4::5:6:7:8");
    v6("1::2:3:4:5:6:7:8"); v6(":1:2:3:4:5:6:7:8"); v6("1:2:3:4:5:6:7:8:"); v6("1::2:"); v6("g::"); v6("1:2:3:4:5:6:7:1.2.3.4");
    v6("::1.2.3"); v6("::1.2.3.4:5"); v6("::256.1.1.1"); v6("1.2.3.4"); v6(""); v6(":"); v6("1: :2"); nl();
    return 0;
}
