/* timegm: the calendar time of *timeptr read as UTC, its fields normalized as mktime normalizes them
   (C23 §7.29.2.4). The one time zone is UTC, so it is mktime's answer. */
#include <time.h>

time_t timegm(struct tm *timeptr)
{
    return mktime(timeptr);
}
