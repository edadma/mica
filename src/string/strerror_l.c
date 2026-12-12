/* strerror_l: the message of the error number errnum in the locale object locale (POSIX.1-2024
   strerror_l), always the "C" locale: strerror's message, which is a string no call overwrites. */
#include <string.h>

char *strerror_l(int errnum, locale_t locale)
{
    return strerror(errnum);
}
