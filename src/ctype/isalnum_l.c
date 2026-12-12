/* isalnum_l: isalnum in the locale object locale (POSIX.1-2024 isalnum_l), always the "C" locale. */
#include <ctype.h>

int isalnum_l(int c, locale_t locale)
{
    return isalnum(c);
}
