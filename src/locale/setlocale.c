/* setlocale: selects the locale of category (C99 §7.11.1.1, POSIX.1-2024 setlocale). The one locale is
   "C", which is the POSIX locale: "C", "POSIX", and "", the native environment, which here is "C",
   select it and answer "C"; a null locale asks which is selected, "C"; any other name, or a category
   that is no LC_ macro (LC_MESSAGES is the last), answers NULL and changes nothing. */
#include <locale.h>
#include <string.h>

char *setlocale(int category, const char *locale)
{
    if ((unsigned)category > LC_MESSAGES)
        return NULL;
    if (locale && locale[0] && strcmp(locale, "C") && strcmp(locale, "POSIX"))
        return NULL;
    return (char *)"C";
}
