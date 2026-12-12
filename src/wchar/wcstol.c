/* wcstol: the long that the wide string s spells in base (C99 §7.24.4.1.2), read by __yalibc_strto as
   strtol reads a string. A value outside long answers LONG_MAX or LONG_MIN, by its sign, and sets
   errno to ERANGE. */
#include <wchar.h>
#include <limits.h>
#include <errno.h>

unsigned long __yalibc_strto(const char *s, char **end, int base, int *state, int wide);

long wcstol(const wchar_t *restrict s, wchar_t **restrict end, int base)
{
    int state;
    unsigned long n = __yalibc_strto((const char *)s, (char **)end, base, &state, 1);

    /* The greatest magnitude is LONG_MAX, and one more under a minus sign: LONG_MIN's. */
    if (state & 2 || n > (unsigned long)LONG_MAX + (unsigned)state) {
        errno = ERANGE;
        return state & 1 ? LONG_MIN : LONG_MAX;
    }
    return state ? (long)(0ul - n) : (long)n;
}
