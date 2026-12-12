/* sig2str: writes the name of the signal signum into str, without its "SIG", and answers 0; a number
   that is no signal answers -1 and leaves str alone (POSIX.1-2024). SIGRTMIN is "RTMIN" and
   SIGRTMAX "RTMAX"; a realtime signal between them is "RTMIN+n" in the lower half, up to
   (SIGRTMIN + SIGRTMAX) / 2, and "RTMAX-n" above it, n a single digit with the eight there are. No
   name takes more than SIG2STR_MAX bytes. */
#include <signal.h>
#include <string.h>
#include "__signal.h"

int sig2str(int signum, char *str)
{
    int n;

    if (!__YALIBC_IS_SIGNAL(signum))
        return -1;
    if (signum < SIGRTMIN) {
        strcpy(str, __yalibc_sig_names[signum]);
        return 0;
    }
    if (signum <= (SIGRTMIN + SIGRTMAX) / 2) {
        strcpy(str, "RTMIN+");
        n = signum - SIGRTMIN;
    } else {
        strcpy(str, "RTMAX-");
        n = SIGRTMAX - signum;
    }
    if (n == 0)
        str[5] = '\0';
    else {
        str[6] = (char)('0' + n);
        str[7] = '\0';
    }
    return 0;
}
