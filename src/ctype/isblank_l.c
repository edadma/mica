/* isblank_l: isblank in the locale object locale (POSIX.1-2024 isblank_l), always the "C" locale. */
#include <ctype.h>

int isblank_l(int c, locale_t locale)
{
    return isblank(c);
}
