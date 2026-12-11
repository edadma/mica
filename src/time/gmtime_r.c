/* gmtime_r: the broken-down UTC time of *timer in *result, answering result; NULL with errno
   EOVERFLOW, *result untouched, when the year does not fit tm_year's int (POSIX.1-2024 gmtime). The
   calendar is gmtime's own, __yalibc_tm. */
#include <errno.h>
#include "__time.h"

struct tm *gmtime_r(const time_t *restrict timer, struct tm *restrict result)
{
    if (__yalibc_tm(*timer, result)) {
        errno = EOVERFLOW;
        return NULL;
    }
    return result;
}
