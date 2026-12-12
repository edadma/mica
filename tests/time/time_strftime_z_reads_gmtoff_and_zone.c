// strftime's %z writes tm_gmtoff, seconds east of UTC, as +hhmm or -hhmm, and %Z the string tm_zone
// points to (POSIX.1-2024 strftime: %z [tm_isdst, tm_gmtoff], %Z [tm_isdst, tm_zone]): offsets east
// and west, with minutes, seconds past the minute dropped, and less than a minute west +0000; a
// positive tm_isdst writes as 0 does; a negative one, no zone being determinable, writes no
// characters for either; a null tm_zone writes none for %Z and is not read through; and a zone name
// that does not fit answers 0. What gmtime fills is still "+0000" and "UTC".
#include <time.h>
#include <string.h>
#include "test.h"
static struct tm t;
static void z(long off, const char *zone, int dst) {
    char b[32];
    t.tm_gmtoff = off; t.tm_zone = zone; t.tm_isdst = dst;
    memset(b, '#', sizeof b);
    pd((int)strftime(b, sizeof b, "[%z|%Z]", &t)); ps(b); nl();
}
int main(void) {
    time_t now = 86400;
    char b[8];
    gmtime_r(&now, &t);
    z(0, "UTC", 0);
    z(19800, "IST", 0);
    z(-16200, "NST", 0);
    z(3600, "CET", 0);
    z(7200, "CEST", 1);
    z(-34200, "", 0);
    z(50400, "A zone's long name", 0);
    z(-59, "W", 0); z(59, "E", 0); z(-60, "W", 0); z(3661, "E", 0);
    z(19800, "IST", -1);
    z(-18000, 0, 0);
    z(-18000, 0, -1);
    t.tm_gmtoff = 3600; t.tm_zone = "ABCDEF"; t.tm_isdst = 0;
    pd((int)strftime(b, 7, "%Z", &t)); ps(b); pd((int)strftime(b, 6, "%Z", &t)); pd((int)strftime(b, 5, "%z", &t)); pd((int)strftime(b, 6, "%z", &t)); ps(b); nl();
    t.tm_isdst = -1;
    pd((int)strftime(b, 1, "%z%Z", &t)); pd(b[0]); pd((int)strftime(b, 8, "%Ez%OZ.", &t)); ps(b); nl();
    gmtime_r(&now, &t);
    pd((int)strftime(b, 8, "%z", &t)); ps(b); pd((int)strftime(b, 8, "%Z", &t)); ps(b); nl();
    return 0;
}
