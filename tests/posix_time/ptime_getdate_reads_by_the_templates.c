// getdate reads its string by the first line of DATEMSK's file that takes all of it and fills in
// what the string leaves out from the time now, 2026-12-12 10:20:30, a Saturday: a weekday alone is
// today or the next such day, a month alone its first day and next year's when it is behind, a time
// alone today or tomorrow by its hour, a day alone this month's, a year alone today's date in it.
// getdate_err is 1 with no DATEMSK or an empty one, 2 with no such file, 7 where no line takes the
// whole string and 8 for a day its month does not have. The answer is one structure, overwritten.
#include "test.h"
#include "fd_prelude.h"
#include "tm_prelude.h"
static struct tm *g(const char *s) {
    struct tm *t;
    time_t before = time(NULL), after;

    getdate_err = 0;
    t = getdate(s);
    after = time(NULL);
    // The clock runs on while the program does: a second taken from it prints as "s".
    if (!t) ps("N ");
    else {
        pd(t->tm_year); pd(t->tm_mon); pd(t->tm_mday); pd(t->tm_hour); pd(t->tm_min);
        if (t->tm_sec >= before % 60 && t->tm_sec <= after % 60) ps("s "); else pd(t->tm_sec);
        pd(t->tm_wday); pd(t->tm_yday); pd(t->tm_isdst);
    }
    pd(getdate_err);
    eol();
    return t;
}
int main(void) {
    struct tm *a, *b;

    g("12:00");
    setenv("DATEMSK", "", 1); g("12:00");
    setenv("DATEMSK", "missing", 1); g("12:00");
    setenv("DATEMSK", "tmpl", 1);
    a = g("02/29/2028 01:02:03");
    b = g("Saturday"); pd(a == b); eol();
    g("monday");
    g("December");
    g("March");
    g("12:00");
    g("09:59");
    g("10:00");
    g("February 31");
    g("February 28");
    g("2030");
    g("25");
    g("sun 05");
    g("nonsense");
    g("12:00 x");
    g("");
    return 0;
}
