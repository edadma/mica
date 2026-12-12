/* isalpha_l: isalpha in the locale object locale (POSIX.1-2024 isalpha_l), always the "C" locale. */
#include <ctype.h>

int isalpha_l(int c, locale_t locale)
{
    return isalpha(c);
}
