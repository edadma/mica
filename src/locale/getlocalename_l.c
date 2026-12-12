/* getlocalename_l: the name of the locale of category in the locale object locobj, or in the global
   locale for LC_GLOBAL_LOCALE (POSIX.1-2024 getlocalename_l). Either is the "C" locale, so the name
   is the one setlocale answers when asked which locale category has: "C", or a null pointer for a
   category that is no LC_ macro. */
#include <locale.h>

const char *getlocalename_l(int category, locale_t locobj)
{
    return setlocale(category, NULL);
}
