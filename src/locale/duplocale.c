/* duplocale: a copy of the locale object locobj, or of the global locale for LC_GLOBAL_LOCALE
   (POSIX.1-2024 duplocale). Either is the "C" locale, and a locale object holds nothing a copy could
   change, so the copy is the one locale object; it needs no memory, so ENOMEM never arises. */
#include <locale.h>

locale_t duplocale(locale_t locobj)
{
    return &__yalibc_c_locale;
}
