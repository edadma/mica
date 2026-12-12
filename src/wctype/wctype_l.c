/* wctype_l: wctype in the locale object locale (POSIX.1-2024 wctype_l), always the "C" locale: the
   number of the class property names, 0 for a name that is no class's. */
#include <wctype.h>

wctype_t wctype_l(const char *property, locale_t locale)
{
    return wctype(property);
}
