/* nl_langinfo_l: the string of the item of language information in the locale object locale
   (POSIX.1-2024 nl_langinfo_l), which is always the "C" locale: nl_langinfo's answer. */
#include <langinfo.h>

char *nl_langinfo_l(nl_item item, locale_t locale)
{
    return nl_langinfo(item);
}
