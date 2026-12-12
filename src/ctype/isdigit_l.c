/* isdigit_l: isdigit in the locale object locale (POSIX.1-2024 isdigit_l), always the "C" locale. */
#include <ctype.h>

int isdigit_l(int c, locale_t locale)
{
    return isdigit(c);
}
