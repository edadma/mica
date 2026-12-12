/* What time.h's members share: the broken-down UTC time of
   a time_t, the "C" locale's names of the days and months, the abbreviations being their first three
   letters (C99 §7.23.3.5p7), a clock's reading and the wait for one. */
#ifndef __YALIBC_TIME_H
#define __YALIBC_TIME_H

#include <time.h>

/* Fills *tm with the UTC time t, tm_isdst 0, tm_gmtoff 0 and tm_zone "UTC", and answers 0; answers -1,
   *tm untouched, when the year does not fit tm_year's int. */
int __yalibc_tm(time_t t, struct tm *tm);

/* "Sunday" to "Saturday" by tm_wday, then "January" to "December" by 7 + tm_mon. */
extern const char *const __yalibc_time_names[19];

/* asctime's text of *timeptr at buf, which it answers: 26 bytes for a time whose fields are in range
   and whose year is 1000 to 9999, and never more than 7 + 4 * 3 * sizeof(int) + 3 * sizeof(long) + 6. */
char *__yalibc_asctime(const struct tm *timeptr, char *buf);

/* Reads clock_id into *tp and answers 0, or answers EINVAL, *tp untouched, for a clock id none of
   time.h's three or a clock the target's stub cannot read (errno then as the stub left it). */
int __yalibc_clock(clockid_t clock_id, struct timespec *tp);

/* The wait clock_nanosleep, nanosleep and sleep make, a port hook (README.md § Porting): returns
   once clock_id, CLOCK_REALTIME or CLOCK_MONOTONIC, reads *until or later, answering 0, or answers
   EINVAL when the clock cannot be read. *until is a valid time, tv_sec 0 or more and tv_nsec within
   [0, 1e9). The core's member reads the stubs until then; a port may supply its own. */
int __yalibc_wait_until(clockid_t clock_id, const struct timespec *until);

/* The wait ppoll and pselect make with no descriptor ready (README.md § Polling): answers 0 once
   the interval *timeout has passed on CLOCK_MONOTONIC, never where timeout is null; or -1, errno
   EINVAL for a timeout whose tv_sec is negative or whose tv_nsec is outside [0, 1e9), and EINTR
   once signal.h's count of handlers run is no longer caught — alarm's SIGALRM, sent here as in
   every wait of the library, or a signal the caller's change of mask let through. */
int __yalibc_poll_wait(const struct timespec *timeout, unsigned caught);

#endif
