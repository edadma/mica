/* psignal: writes on stderr message, a colon and a space — where message is neither null nor empty —
   then strsignal's message for signum and a newline (POSIX.1-2024). */
#include <signal.h>
#include <stdio.h>
#include <string.h>

void psignal(int signum, const char *message)
{
    if (message && *message) {
        fputs(message, stderr);
        fputs(": ", stderr);
    }
    fputs(strsignal(signum), stderr);
    fputc('\n', stderr);
}
