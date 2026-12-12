/* __yalibc_c_locale: the one locale object (POSIX.1-2024 newlocale), the "C" locale, which is the
   POSIX locale. It holds nothing: a locale_t is only told from LC_GLOBAL_LOCALE and from a pointer
   that is no locale object by its address. */
#include <locale.h>

struct __yalibc_locale {
    char unused;
};

struct __yalibc_locale __yalibc_c_locale;
