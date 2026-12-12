/* wcwidth: the number of column positions wc takes: 0 for the null wide character, 1 for a printable
   one as iswprint classifies, -1 for any other (POSIX.1-2024 wcwidth). */
#include <wchar.h>
#include <wctype.h>

int wcwidth(wchar_t wc)
{
    if (!wc)
        return 0;
    return iswprint(wc) ? 1 : -1;
}
