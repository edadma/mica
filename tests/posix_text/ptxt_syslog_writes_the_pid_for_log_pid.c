// With LOG_PID among openlog's options each line carries the process's id after the ident,
// "ident[pid]: message", the id what getpid answers; without it the line is "ident: message". A null
// ident with LOG_PID leaves "[pid]: message", an empty ident the same, and a later openlog without
// LOG_PID takes the id away again (POSIX.1-2024 openlog: LOG_PID logs the process ID with each message).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <stdio.h>
#include <syslog.h>
#include <unistd.h>
int main(void) {
    char want[32];
    openlog("prog", LOG_CONS, LOG_USER);
    syslog(LOG_ERR, "no pid");
    openlog("prog", LOG_CONS | LOG_PID, LOG_USER);
    syslog(LOG_ERR, "pid %d", 7);
    openlog(0, LOG_PID | LOG_CONS | LOG_NDELAY, LOG_USER);
    syslog(LOG_ERR, "pid alone");
    openlog("", LOG_PID | LOG_CONS, LOG_USER);
    syslog(LOG_ERR, "empty ident");
    openlog("prog", LOG_PID, LOG_USER);
    syslog(LOG_ERR, "discarded");
    openlog("again", LOG_CONS, LOG_USER);
    syslog(LOG_ERR, "pid gone");
    snprintf(want, sizeof want, "[%ld]", (long)getpid()); ps(want); nl();
    return 0;
}
