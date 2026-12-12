/* asctime: *timeptr as C99 §7.23.3.1's algorithm writes it, "Sun Sep 16 01:03:52 1973\n", in a
   static array each call overwrites and asctime_r never touches. The array holds the longest text
   __yalibc_asctime writes, so where C99 leaves the result undefined it is still never overrun: a
   field out of its range is written in full, a day or month number with no name as "???", and the
   year is tm_year + 1900 computed in a long. */
#include "__time.h"

static char r[7 + 4 * 3 * sizeof(int) + 3 * sizeof(long) + 6];

char *asctime(const struct tm *timeptr)
{
    return __yalibc_asctime(timeptr, r);
}
