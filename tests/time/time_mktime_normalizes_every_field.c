// mktime normalizes every field and recomputes tm_wday and tm_yday, ignoring the values they held
// (99 and 999 here) and tm_isdst (1 and -1 among these), which it sets to 0: a 13th month, a 0th
// and a -1st day, a 60th second, a -1st second (1969-12-31 23:59:59, whose time is -1), a -1st
// month, 2000-02-29 noon, 1900-01-01, 2100-02-29 (March 1st), 2038-01-19 03:14:08, an hour of -25, a
// minute of -1441, C99's 1973-09-16 01:03:52, 9999-12-31 23:59:59, 1 BC, and a month of -25 with a
// day of 400.
#include "test.h"
#include "time_time_prelude.h"
static void mt(struct tm t) { pll(mktime(&t)); ptm(&t); nl(); }
int main(void) {
    mt(mk(123, 12, 1, 0, 0, 0, 0)); mt(mk(124, 2, 0, 0, 0, 0, 0)); mt(mk(124, 0, -1, 0, 0, 0, 0));
    mt(mk(124, 0, 1, 23, 59, 60, 0)); mt(mk(70, 0, 1, 0, 0, -1, 0)); mt(mk(124, -1, 1, 0, 0, 0, 0));
    mt(mk(100, 1, 29, 12, 0, 0, 1)); mt(mk(0, 0, 1, 0, 0, 0, 0)); mt(mk(200, 1, 29, 0, 0, 0, -1));
    mt(mk(138, 0, 19, 3, 14, 8, 0)); mt(mk(70, 0, 1, -25, 0, 0, 0)); mt(mk(124, 1, 1, 0, -1441, 0, 0));
    mt(mk(73, 8, 16, 1, 3, 52, 0)); mt(mk(8099, 11, 31, 23, 59, 59, 0)); mt(mk(-1901, 0, 1, 0, 0, 0, 0));
    mt(mk(124, -25, 400, 0, 0, 0, 0));
    return 0;
}
