/* Date and time (C99 §7.23). The one time zone is UTC: localtime is gmtime and
   mktime reads its structure as UTC, as timegm does. Each function is its own member of the library. */
#ifndef _TIME_H
#define _TIME_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#define NULL ((void *)0)

/* clock's ticks a second: milliseconds. */
#define CLOCKS_PER_SEC 1000

/* Processor time in CLOCKS_PER_SEC ticks, wrapping past ULONG_MAX of them: after about 49.7 days where
   long is of 32 bits. This type, time_t and clockid_t are sys/types.h's too, under the same guards. */
#ifndef __YALIBC_CLOCK_T
#define __YALIBC_CLOCK_T
typedef unsigned long clock_t;
#endif

/* Seconds since 1970-01-01 00:00:00 UTC, leap seconds not counted. */
#ifndef __YALIBC_TIME_T
#define __YALIBC_TIME_T
typedef long long time_t;
#endif

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
    /* POSIX.1-2024's: the seconds east of UTC, always 0, and the zone's name, always "UTC", in every
       structure the library fills. */
    long tm_gmtoff;
    const char *tm_zone;
};

clock_t clock(void);
double difftime(time_t time1, time_t time0);
time_t mktime(struct tm *timeptr);
time_t time(time_t *timer);
char *asctime(const struct tm *timeptr);
char *ctime(const time_t *timer);
struct tm *gmtime(const time_t *timer);
struct tm *localtime(const time_t *timer);
size_t strftime(char *restrict s, size_t maxsize, const char *restrict format,
                const struct tm *restrict timeptr);

/* POSIX.1-2024's and C23's: the broken-down time in the caller's structure, asctime's
   and ctime's text in the caller's array of at least 26 bytes (a year outside 1000 to 9999
   is written in full and can pass 26), the calendar time of a structure read as UTC, and
   the parse of a date and time. */
struct tm *gmtime_r(const time_t *restrict timer, struct tm *restrict result);
struct tm *localtime_r(const time_t *restrict timer, struct tm *restrict result);
char *asctime_r(const struct tm *restrict tm, char *restrict buf);
char *ctime_r(const time_t *clock, char *buf);
time_t timegm(struct tm *timeptr);
char *strptime(const char *restrict buf, const char *restrict format, struct tm *restrict tm);

/* POSIX.1-2024's clocks and sleeps, and C17's timespec_get. A
   time as seconds and nanoseconds, tv_nsec from 0 to 999,999,999. */
struct timespec {
    time_t tv_sec;
    long tv_nsec;
};

/* A clock: the calendar time, in whole seconds from the target's _time; the cycles since reset, from
   its _clock, which never go back; and the processor time of the one process, the same cycles. */
#ifndef __YALIBC_CLOCKID_T
#define __YALIBC_CLOCKID_T
typedef int clockid_t;
#endif
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1
#define CLOCK_PROCESS_CPUTIME_ID 2

/* clock_nanosleep's flag: the time is the clock's reading to wait for, not an interval. */
#define TIMER_ABSTIME 1

/* timespec_get's base: the calendar time, CLOCK_REALTIME's. */
#define TIME_UTC 1

int clock_gettime(clockid_t clock_id, struct timespec *tp);
int clock_getres(clockid_t clock_id, struct timespec *res);
int clock_nanosleep(clockid_t clock_id, int flags, const struct timespec *rqtp, struct timespec *rmtp);
int nanosleep(const struct timespec *rqtp, struct timespec *rmtp);
int timespec_get(struct timespec *ts, int base);

/* POSIX.1-2024's strftime of a locale object (README.md § Locale objects), which is always the "C"
   locale: strftime. */
#ifndef __YALIBC_LOCALE_T
#define __YALIBC_LOCALE_T
typedef struct __yalibc_locale *locale_t;
#endif

size_t strftime_l(char *restrict s, size_t maxsize, const char *restrict format,
                  const struct tm *restrict timeptr, locale_t locale);

/* POSIX.1-2024's time zone, getdate, the setting of a clock, a process's clock and the timers
   (README.md § Time zone, getdate and timers). pid_t and timer_t are sys/types.h's too. */
#ifndef __YALIBC_PID_T
#define __YALIBC_PID_T
typedef int pid_t;
#endif
#ifndef __YALIBC_TIMER_T
#define __YALIBC_TIMER_T
typedef int timer_t;
#endif

/* signal.h's, whose contents that header gives. */
struct sigevent;

/* A timer's period and the time to its next expiry. */
struct itimerspec {
    struct timespec it_interval;
    struct timespec it_value;
};

/* The processor time of the one thread: named, as POSIX asks, and read by no function
   (_POSIX_THREAD_CPUTIME is 0), each answering EINVAL for it. */
#define CLOCK_THREAD_CPUTIME_ID 3

/* The one zone, UTC: tzset leaves both names "UTC", timezone 0 and daylight 0 whatever TZ says. */
extern int daylight;
extern long timezone;
extern char *tzname[];
void tzset(void);

/* Why getdate answered a null pointer, 1 to 8. */
extern int getdate_err;
struct tm *getdate(const char *string);

int clock_settime(clockid_t clock_id, const struct timespec *tp);
int clock_getcpuclockid(pid_t pid, clockid_t *clock_id);
int timer_create(clockid_t clockid, struct sigevent *restrict evp, timer_t *restrict timerid);
int timer_delete(timer_t timerid);
int timer_getoverrun(timer_t timerid);
int timer_gettime(timer_t timerid, struct itimerspec *value);
int timer_settime(timer_t timerid, int flags, const struct itimerspec *restrict value,
                  struct itimerspec *restrict ovalue);

#endif
