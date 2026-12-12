/* syslog: logs the message, formatted as printf formats it with %m standing for the message of the
   errno it was called with (POSIX.1-2024 syslog). There is no system logger: where openlog's options
   have LOG_CONS, which asks for the console when the logger cannot be reached, the line

       ident: message

   goes to the standard error stream (descriptor 2) — "ident[pid]: message" where the options have
   LOG_PID, the pid getpid's; the ident left out where there is none, and the colon with it where
   there is no pid either; a newline added where the message does not end in one — and otherwise the
   message is discarded. A priority setlogmask's mask leaves out is discarded first. The format after %m's
   expansion is cut at 126 bytes, never within a %% or a %m, and the message at 254. errno is left as it was. */
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>
#include "__syslog.h"

void syslog(int priority, const char *message, ...)
{
    static char format[128], line[256];
    int saved = errno, n;
    size_t k = 0;
    va_list ap;

    if (!(__yalibc_log.mask & LOG_MASK(priority & 7)) || !(__yalibc_log.option & LOG_CONS))
        return;
    while (*message && k < sizeof format - 2) {
        if (message[0] == '%' && message[1] == 'm') {
            const char *e = strerror(saved);

            for (; *e && k < sizeof format - 2; e++) {
                if (*e == '%')
                    format[k++] = '%';
                format[k++] = *e;
            }
            message += 2;
        } else {
            if (message[0] == '%' && message[1] == '%')
                format[k++] = *message++;
            format[k++] = *message++;
        }
    }
    format[k] = 0;
    va_start(ap, message);
    n = vsnprintf(line, sizeof line - 1, format, ap);
    va_end(ap);
    if (n < 0)
        n = 0;
    if (n > (int)sizeof line - 2)
        n = (int)sizeof line - 2;
    if (!n || line[n - 1] != '\n')
        line[n++] = '\n';
    if (__yalibc_log.ident)
        write(2, __yalibc_log.ident, strlen(__yalibc_log.ident));
    if (__yalibc_log.option & LOG_PID) {
        char pid[24];
        int k = snprintf(pid, sizeof pid, "[%ld]", (long)getpid());

        write(2, pid, (size_t)k);
    }
    if (__yalibc_log.ident || (__yalibc_log.option & LOG_PID))
        write(2, ": ", 2);
    write(2, line, (size_t)n);
    errno = saved;
}
