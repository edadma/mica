// The week numbers across year boundaries (C99 §7.23.3.5p3): %U from the first Sunday, %W from the first
// Monday, the days before in week 0; %V the ISO 8601 week, Monday first and week 1 holding January
// 4th, with %G and %g its year — 2004-01-01, a Thursday, in week 1; 2005-01-01 and 2010-01-03 in week
// 53 of the year before; 2008-12-29 in week 1 of the next; 1999-01-01 in 1998's week 53.
#include "test.h"
#include "time_time_prelude.h"
static void wk(int y, int m, int d) { struct tm t = mk(y, m, d, 0, 0, 0, 0); mktime(&t); sf("%F %a %j %u %w %U %W %V %G %g", &t); }
int main(void) {
    wk(104, 0, 1); wk(105, 0, 1); wk(108, 11, 29); wk(110, 0, 3); wk(104, 11, 31); wk(105, 11, 31);
    wk(121, 0, 3); wk(0, 0, 1); wk(120, 11, 31); wk(109, 11, 31); wk(99, 0, 1);
    return 0;
}
