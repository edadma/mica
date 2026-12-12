/* getdate and getdate_err: string read as a date and time by the first template that takes all of
   it, the templates being the lines of the file the environment's DATEMSK names, each a strptime
   format (POSIX.1-2024 getdate, docs/libc.md § Time zone, getdate and timers). It answers a
   structure of the library's, overwritten by the next call, or a null pointer with getdate_err:

     1  DATEMSK is not set, or is empty
     2  the file cannot be opened for reading
     3  the file's status cannot be read
     4  the file is not a regular file
     5  reading the file failed
     6  there is no memory for a line
     7  no line takes the string
     8  the string names no time: a day its month does not have, a time time_t cannot hold, or the
        calendar time cannot be read to fill in what the string leaves out

   What the string leaves out comes from the time now, UTC as everywhere: with no hour, minute or
   second, all three are now's, and with one of them the others are 0; the year is this year; a
   month alone is that month's first day, next year's when the month is before this one and no year
   is given; a weekday alone is today when it is today's, else the next such day; with no date at
   all the day is today, or tomorrow when the hour given is before this hour. A weekday beside a
   date is read and not used. A day of the month alone is that day of this month. */
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

int getdate_err;

static struct tm result;

/* Puts *tm's fields in their ranges and answers whether time_t cannot hold the time: mktime's -1,
   which is also the last second of 1969. */
static int unheld(struct tm *tm)
{
    return mktime(tm) == (time_t)-1 && tm->tm_year != 69;
}

/* The date and time of *tm, each field strptime did not set being -1 (tm_year INT_MIN), filled in
   from *now into result; answers 0, or 8 for no time. */
static int fill(struct tm *tm, const struct tm *now)
{
    int no_time = tm->tm_hour < 0 && tm->tm_min < 0 && tm->tm_sec < 0;
    int no_year = tm->tm_year == INT_MIN, no_mon = tm->tm_mon < 0, no_mday = tm->tm_mday < 0;
    int days = 0, mday;

    if (no_time) {
        tm->tm_hour = now->tm_hour;
        tm->tm_min = now->tm_min;
        tm->tm_sec = now->tm_sec;
    } else {
        if (tm->tm_hour < 0)
            tm->tm_hour = 0;
        if (tm->tm_min < 0)
            tm->tm_min = 0;
        if (tm->tm_sec < 0)
            tm->tm_sec = 0;
    }
    if (no_year)
        tm->tm_year = now->tm_year;
    if (!no_mon) {
        if (no_mday)
            tm->tm_mday = 1;
        if (no_year && tm->tm_mon < now->tm_mon)
            tm->tm_year++;
    } else {
        tm->tm_mon = now->tm_mon;
        if (no_mday) {
            tm->tm_mday = now->tm_mday;
            if (no_year) {
                if (tm->tm_wday >= 0)
                    days = (tm->tm_wday - now->tm_wday + 7) % 7;
                else if (!no_time && tm->tm_hour < now->tm_hour)
                    days = 1;
            }
        }
    }
    mday = tm->tm_mday;
    tm->tm_isdst = 0;
    if (unheld(tm) || tm->tm_mday != mday)
        return 8;
    if (days) {
        tm->tm_mday += days;
        if (unheld(tm))
            return 8;
    }
    result = *tm;
    return 0;
}

struct tm *getdate(const char *string)
{
    const char *name = getenv("DATEMSK");
    FILE *f;
    struct stat sb;
    struct tm tm, now;
    char *line = 0, *end;
    size_t cap = 0;
    time_t t;
    int err = 0;

    if (!name || !*name)
        err = 1;
    else if (!(f = fopen(name, "r")))
        err = 2;
    if (err) {
        getdate_err = err;
        return 0;
    }
    if (fstat(fileno(f), &sb) != 0)
        err = 3;
    else if (!S_ISREG(sb.st_mode))
        err = 4;
    while (!err) {
        if (getline(&line, &cap, f) < 0) {
            err = !ferror(f) ? 7 : errno == ENOMEM ? 6 : 5;
            break;
        }
        line[strcspn(line, "\n")] = '\0';
        tm.tm_sec = tm.tm_min = tm.tm_hour = tm.tm_mday = tm.tm_mon = tm.tm_wday = -1;
        tm.tm_year = INT_MIN;
        end = strptime(string, line, &tm);
        if (end && !*end) {
            t = time(0);
            err = t == (time_t)-1 || !gmtime_r(&t, &now) ? 8 : fill(&tm, &now);
            break;
        }
    }
    free(line);
    fclose(f);
    if (err) {
        getdate_err = err;
        return 0;
    }
    return &result;
}
