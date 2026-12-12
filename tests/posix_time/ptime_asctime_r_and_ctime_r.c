// asctime_r writes asctime's 26 bytes, the null included, into the caller's array and answers it,
// touching nothing past them: the epoch, a leap day, the last second a 32-bit time_t holds, a second
// before the epoch and 1900's first day, then a structure no time made, whose tm_wday it trusts.
// ctime_r writes the same for the time itself, UTC being the one zone, and where the year does not
// fit tm_year answers NULL with EOVERFLOW and leaves the array. Neither touches the array asctime and
// ctime answer, which is not the caller's. time.h declares both with POSIX.1-2024's types.
#include "test.h"
#include "posix_prelude.h"
#include "time_prelude.h"
static char buf[27];
static void fill(void) { int i; for (i = 0; i < 27; i++) buf[i] = '#'; }
static void whole(void) { pd(buf[24] == '\n' && buf[25] == '\0' && buf[26] == '#'); ps(buf); }
int main(void) {
    static const long long ts[] = { 0, 1709210096, 2147483647, -1, -2208988800ll };
    char *(*a)(const struct tm *restrict, char *restrict) = asctime_r;
    char *(*c)(const time_t *, char *) = ctime_r;
    char other[26];
    char *s;
    int i;
    time_t t;
    for (i = 0; i < 5; i++) { t = ts[i]; clr(); gmtime_r(&t, &tm); fill(); pd(a(&tm, buf) == buf); whole(); }
    for (i = 0; i < 5; i++) { t = ts[i]; fill(); pd(c(&t, buf) == buf); whole(); }
    clr(); tm.tm_sec = 52; tm.tm_min = 3; tm.tm_hour = 1; tm.tm_mday = 16; tm.tm_mon = 8; tm.tm_year = 73; tm.tm_wday = 0;
    fill(); pd(asctime_r(&tm, buf) == buf); whole();
    t = 1ll << 62; fill(); errno = 0; pd(ctime_r(&t, buf) == NULL); pd(errno == EOVERFLOW); pd(buf[0] == '#' && buf[25] == '#'); ps(".\n");
    s = asctime(&tm); t = 1709210096; gmtime_r(&t, &tm);
    pd(asctime_r(&tm, other) == other); pd(s != other); ps(s);
    t = 0; pd(ctime_r(&t, buf) == buf); ps(s);
    t = -1; s = ctime(&t); t = 2147483647; pd(ctime_r(&t, other) == other); pd(s != other); ps(s);
    ps(other);
    return 0;
}
