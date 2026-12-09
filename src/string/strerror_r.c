/* strerror_r: strerror's message for errnum written at strerrbuf, at most buflen - 1 bytes of it and a
   NUL, nothing at all when buflen is 0 (POSIX.1-2024 strerror_r, the XSI form). Answers 0, or an error
   number and leaves errno alone: EINVAL when errnum is no number of errno.h — the message written is
   then strerror's "Unknown error" — else ERANGE when the message and its NUL do not fit in buflen. */
#include <errno.h>
#include <string.h>

int strerror_r(int errnum, char *strerrbuf, size_t buflen)
{
    const char *m = strerror(errnum);
    int cut = strlcpy(strerrbuf, m, buflen) >= buflen;

    return m == strerror(-1) ? EINVAL : cut ? ERANGE : 0;
}
