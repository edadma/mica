/* isprint_l: isprint in the locale object locale (POSIX.1-2024 isprint_l), always the "C" locale. */
#include <ctype.h>

int isprint_l(int c, locale_t locale)
{
    return isprint(c);
}
