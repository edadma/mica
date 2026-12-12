/* kill: sends the signal sig to the process pid, or with sig 0 only checks that it could
   (POSIX.1-2024). One process exists, getpid()'s, alone in its group: pid its id, 0 (the caller's
   group), -1 (every process it may signal) or minus its id (the group it leads) is the process
   itself, to which the signal is sent as raise sends it, kill answering 0 once a handler has
   returned. A number that is neither 0 nor a signal answers -1 with errno EINVAL; any other pid -1
   with ESRCH, there being no such process or group. */
#include <signal.h>
#include <errno.h>
#include <unistd.h>
#include "__signal.h"

static const union sigval no_value;

int kill(pid_t pid, int sig)
{
    pid_t self = getpid();

    if (sig != 0 && !__YALIBC_IS_SIGNAL(sig)) {
        errno = EINVAL;
        return -1;
    }
    if (pid != self && pid != 0 && pid != -1 && pid != -self) {
        errno = ESRCH;
        return -1;
    }
    if (sig != 0)
        __yalibc_sig_send(sig, SI_USER, no_value);
    return 0;
}
