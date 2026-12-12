/* openlog: sets what later syslog calls use — ident, the string before each message (kept by its
   address, as it is given), the options logopt and the default facility (POSIX.1-2024 openlog).
   There is no logger to connect to, so LOG_NDELAY and LOG_ODELAY ask for nothing; a facility of 0
   leaves the default as it was. */
#include <syslog.h>
#include "__syslog.h"

void openlog(const char *ident, int logopt, int facility)
{
    __yalibc_log.ident = ident;
    __yalibc_log.option = logopt;
    if (facility)
        __yalibc_log.facility = facility;
}
