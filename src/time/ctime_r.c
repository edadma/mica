/* ctime_r: asctime_r(localtime_r(clock, &tm), buf) (POSIX.1-2024 ctime), buf at least 26 bytes;
   NULL, buf untouched and errno as localtime_r left it, where localtime_r answers NULL. A year past
   9999 or before 1000 is undefined as in asctime_r: the text is written in full. */
#include <time.h>

char *ctime_r(const time_t *clock, char *buf)
{
    struct tm tm;

    return localtime_r(clock, &tm) ? asctime_r(&tm, buf) : NULL;
}
