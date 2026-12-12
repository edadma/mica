/* newlocale: a locale object whose categories in category_mask are those of the locale named, the
   rest base's or the POSIX locale's (POSIX.1-2024 newlocale). The one locale is "C": "C", "POSIX" and
   "", the native environment, name it, and base, when it is a locale object, is that locale already,
   so the answer is the one locale object whatever the mask chooses. A mask with a bit that is no
   category's, or a null name, answers a null locale_t and EINVAL; any other name for a mask that
   chooses a category answers a null locale_t and ENOENT, its locale data being not available. */
#include <errno.h>
#include <locale.h>
#include <string.h>

locale_t newlocale(int category_mask, const char *locale, locale_t base)
{
    if ((category_mask & ~LC_ALL_MASK) || !locale) {
        errno = EINVAL;
        return (locale_t)0;
    }
    if (category_mask && locale[0] && strcmp(locale, "C") && strcmp(locale, "POSIX")) {
        errno = ENOENT;
        return (locale_t)0;
    }
    return &__yalibc_c_locale;
}
