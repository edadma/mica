/* iscntrl_l: iscntrl in the locale object locale (POSIX.1-2024 iscntrl_l), always the "C" locale. */
#include <ctype.h>

int iscntrl_l(int c, locale_t locale)
{
    return iscntrl(c);
}
