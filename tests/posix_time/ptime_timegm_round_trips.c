// timegm answers the time gmtime_r broke down, at each of those times; it normalizes as mktime does —
// 2024-02-30 is March 1st, a Friday, day 60 — and writes the fields back; and answers -1 with the
// structure untouched where the year does not fit (C23 timegm).
#include "test.h"
#include "posix_prelude.h"
#include "time_prelude.h"
int main(void) {
    static const long long ts[] = { 0, 1709210096, 2147483647, 2147483648ll, -1, -31536000, -2208988800ll };
    int i;
    time_t t;
    for (i = 0; i < 7; i++) { t = ts[i]; gmtime_r(&t, &tm); pd(timegm(&tm) == t); }
    nl();
    clr(); tm.tm_year = 124; tm.tm_mon = 1; tm.tm_mday = 30; tm.tm_hour = tm.tm_min = tm.tm_sec = 0; pll(timegm(&tm)); show();
    clr(); tm.tm_year = 124; tm.tm_mon = 0; tm.tm_mday = 1; tm.tm_hour = 0; tm.tm_min = 0; tm.tm_sec = -1; pll(timegm(&tm)); show();
    return 0;
}
