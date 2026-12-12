/* nl_langinfo: the string of the item of language information in the current locale (POSIX.1-2024
   nl_langinfo), which is "C", the POSIX locale (XBD 7.3): the codeset UTF-8, the formats strftime's
   %c, %x, %X and %r stand for, "AM" and "PM", the names of the days and months and their
   abbreviations, the first three letters, the alternative month names the same as the months', the
   radix character ".", the expressions a yes and a no answer match, and the empty string for the era
   items, the alternative digits, the thousands separator and the currency symbol, which the locale
   has none of, and for a number that is no item. An abbreviation is written into an array the next
   call asking for one overwrites, as the page allows. */
#include <langinfo.h>
#include "__time.h"

static const char *const text[10] = {
    "UTF-8", "%a %b %e %H:%M:%S %Y", "%m/%d/%y", "%H:%M:%S", "%I:%M:%S %p", "AM", "PM", ".", "^[yY]", "^[nN]"
};

char *nl_langinfo(nl_item item)
{
    static char abbreviation[4];
    unsigned i = (unsigned)item;
    const char *name;

    /* The alternative month names and their abbreviations are the months' own. */
    if (i - ALTMON_1 < 12)
        i -= ALTMON_1 - MON_1;
    else if (i - ABALTMON_1 < 12)
        i -= ABALTMON_1 - ABMON_1;
    if (i < ABDAY_1)
        return (char *)__yalibc_time_names[i];
    if (i < ALTMON_1) {
        name = __yalibc_time_names[i - ABDAY_1];
        abbreviation[0] = name[0];
        abbreviation[1] = name[1];
        abbreviation[2] = name[2];
        return abbreviation;
    }
    if (i - CODESET < 10)
        return (char *)text[i - CODESET];
    return (char *)"";
}
