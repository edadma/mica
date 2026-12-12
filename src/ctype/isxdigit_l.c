/* isxdigit_l: isxdigit in the locale object locale (POSIX.1-2024 isxdigit_l), always the "C" locale. */
#include <ctype.h>

int isxdigit_l(int c, locale_t locale)
{
    return isxdigit(c);
}
