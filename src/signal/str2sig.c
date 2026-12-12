/* str2sig: stores in *pnum the number of the signal str names and answers 0, or answers -1, *pnum
   untouched, for a string that names none (POSIX.1-2024). str is a signal's name without its
   "SIG", exactly as sig2str writes it; "RTMIN", "RTMAX", "RTMIN+n" or "RTMAX-n" with n a decimal
   number from 1 to SIGRTMAX - SIGRTMIN - 1, either form for any realtime signal between the two;
   or the decimal digits of a signal's number, with no sign and no space. */
#include <signal.h>
#include <string.h>
#include "__signal.h"

/* The decimal number s holds and nothing else, or -1: no digit, another character, or more than
   three digits. */
static int number(const char *s)
{
    int n = 0, digits = 0;

    for (; *s >= '0' && *s <= '9'; s++) {
        if (++digits > 3)
            return -1;
        n = n * 10 + (*s - '0');
    }
    return *s == '\0' && digits ? n : -1;
}

int str2sig(const char *restrict str, int *restrict pnum)
{
    int n;

    if (str[0] >= '0' && str[0] <= '9') {
        n = number(str);
        if (!__YALIBC_IS_SIGNAL(n))
            return -1;
        *pnum = n;
        return 0;
    }
    if (strncmp(str, "RTM", 3) == 0 && (strncmp(str + 3, "IN", 2) == 0 || strncmp(str + 3, "AX", 2) == 0)) {
        int min = str[3] == 'I';

        n = 0;
        if (str[5] != '\0') {
            if (str[5] != (min ? '+' : '-'))
                return -1;
            n = number(str + 6);
            if (n < 1 || n > SIGRTMAX - SIGRTMIN - 1)
                return -1;
        }
        *pnum = min ? SIGRTMIN + n : SIGRTMAX - n;
        return 0;
    }
    if (str[0] == '\0')
        return -1;
    for (n = 1; n < 32; n++)
        if (strcmp(str, __yalibc_sig_names[n]) == 0) {
            *pnum = n;
            return 0;
        }
    return -1;
}
