// `syslog` cuts a message at 254 bytes and adds the newline: a %s of 300 bytes writes 254 of them;
// and it cuts the format at 126 bytes: one of 130 writes 126 (POSIX.1-2024 syslog; the limits are
// yalibc's).
#include "test.h"
#include "posix_prelude.h"
#include <syslog.h>
int main(void) {
    static char s[301], f[131];
    memset(s, 'a', 300);
    memset(f, 'b', 130);
    openlog(0, LOG_CONS, LOG_USER);
    syslog(LOG_INFO, "%s", s);
    syslog(LOG_INFO, f);
    nl();
    return 0;
}
