/* tzset, tzname, timezone and daylight: the time zone localtime, mktime and strftime use
   (POSIX.1-2024 tzset, docs/libc.md § Time zone, getdate and timers). The one zone is UTC whatever
   TZ says, so the variables start as tzset leaves them: both names "UTC", no seconds west of UTC and
   no daylight saving time. tzset sets them so again, a program having been free to write them. */
#include <time.h>

static char utc[] = "UTC";

int daylight;
long timezone;
char *tzname[2] = { utc, utc };

void tzset(void)
{
    tzname[0] = utc;
    tzname[1] = utc;
    timezone = 0;
    daylight = 0;
}
