// gmtime_r fills the caller's structure and answers it: the epoch, a leap day, the last second a 32-bit
// time_t holds and the one after (yalibc's time_t is 64 bits, so 2038 is a year like any), a second
// before the epoch, 1969's first day and 1900's; past what tm_year holds it answers NULL with
// EOVERFLOW and leaves the structure; localtime_r answers the same, UTC being the one zone
// (POSIX.1-2024 gmtime, localtime).
#include "test.h"
#include "posix_prelude.h"
#include "time_prelude.h"
int main(void) {
    static const long long ts[] = { 0, 1709210096, 2147483647, 2147483648ll, -1, -31536000, -2208988800ll };
    int i;
    time_t t;
    for (i = 0; i < 7; i++) { t = ts[i]; clr(); if (gmtime_r(&t, &tm) != &tm) ps("bad "); show(); }
    t = 1709210096; clr(); pd(localtime_r(&t, &tm) == &tm); show();
    t = 1ll << 62; clr(); tm.tm_sec = 99; errno = 0; pd(gmtime_r(&t, &tm) == NULL); pd(errno == EOVERFLOW); pd(localtime_r(&t, &tm) == NULL); show();
    return 0;
}
