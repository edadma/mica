/* localtime_r: the local time of *timer in *result (POSIX.1-2024 localtime). The one time zone is
   UTC, so it is gmtime_r's answer. */
#include <time.h>

struct tm *localtime_r(const time_t *restrict timer, struct tm *restrict result)
{
    return gmtime_r(timer, result);
}
