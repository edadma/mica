// There is no system logger: before openlog, and without LOG_CONS, `syslog` discards the message;
// with LOG_CONS it writes "ident: message" ("ident[pid]: message" with LOG_PID) and a newline to the standard error stream, the newline
// not doubled, %m the message of the errno it was called with and %% a '%', errno left alone.
// `setlogmask` answers the mask before (every priority, 255, at the start), keeps it for 0, and the
// priorities it leaves out are discarded; `closelog` leaves openlog's settings; a null ident has no
// prefix, and an empty message is then an empty line (POSIX.1-2024 syslog, openlog, closelog, setlogmask).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <syslog.h>
int main(void) {
    syslog(LOG_ERR, "dropped %d", 1);
    openlog("prog", LOG_CONS | LOG_PID, LOG_LOCAL0);
    syslog(LOG_ERR, "value %d and %s", 42, "text");
    syslog(LOG_INFO | LOG_USER, "ends with newline\n");
    errno = ENOENT; syslog(LOG_WARNING, "open: %m (100%%)"); pd(errno);
    pd(setlogmask(0)); pd(setlogmask(LOG_UPTO(LOG_WARNING))); pd(setlogmask(0));
    syslog(LOG_NOTICE, "masked");
    syslog(LOG_WARNING, "passes");
    pd(setlogmask(LOG_MASK(LOG_DEBUG)));
    syslog(LOG_ERR, "masked too");
    syslog(LOG_DEBUG, "debug only");
    closelog();
    syslog(LOG_DEBUG, "after closelog");
    openlog(0, LOG_CONS, 0);
    syslog(LOG_DEBUG, "no ident");
    syslog(LOG_DEBUG, "");
    openlog("x", LOG_NDELAY, LOG_USER);
    syslog(LOG_DEBUG, "discarded");
    nl();
    return 0;
}
