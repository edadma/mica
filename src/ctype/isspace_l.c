/* isspace_l: isspace in the locale object locale (POSIX.1-2024 isspace_l), always the "C" locale. */
#include <ctype.h>

int isspace_l(int c, locale_t locale)
{
    return isspace(c);
}
