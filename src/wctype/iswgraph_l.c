/* iswgraph_l: iswgraph in the locale object locale (POSIX.1-2024 iswgraph_l), always the "C" locale. */
#include <wctype.h>

int iswgraph_l(wint_t wc, locale_t locale)
{
    return iswgraph(wc);
}
