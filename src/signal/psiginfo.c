/* psiginfo: psignal for the signal *pinfo tells of, its si_signo (POSIX.1-2024): message, a colon
   and a space — where message is neither null nor empty — then the signal's message and a newline,
   on stderr. */
#include <signal.h>

void psiginfo(const siginfo_t *pinfo, const char *message)
{
    psignal(pinfo->si_signo, message);
}
