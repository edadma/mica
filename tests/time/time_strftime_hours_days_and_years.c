// %I is 12 at midnight and at noon, %p AM before noon and PM from it; %e pads a one-digit day with a
// space; %j is three digits. Years of any width and before 0 (`docs/libc.md` § Time): %Y as it
// stands, %C the year over 100 truncated, two digits at least, %y the last two digits of its
// magnitude.
#include "test.h"
#include "time_time_prelude.h"
int main(void) {
    int h[6] = {0, 1, 11, 12, 13, 23}, i;
    struct tm t;
    for (i = 0; i < 6; i++) { t = mk(99, 11, 31, h[i], 0, 0, 0); mktime(&t); sf("%H %I %p", &t); }
    t = mk(124, 0, 5, 0, 0, 0, 0); mktime(&t); sf("[%e] [%d] [%j]", &t);
    t.tm_year = 12345 - 1900; sf("%Y %C %y", &t);
    t.tm_year = 5 - 1900; sf("%Y %C %y", &t);
    t.tm_year = -1 - 1900; sf("%Y %C %y", &t);
    t.tm_year = -250 - 1900; sf("%Y %C %y", &t);
    return 0;
}
