// The one zone is UTC: tzname, timezone and daylight say so before tzset is called, and tzset says
// so again whatever TZ holds and whatever a program wrote into them.
#include "test.h"
#include "fd_prelude.h"
#include <time.h>
static void zone(void) { ps(tzname[0]); putchar(' '); ps(tzname[1]); putchar(' '); pd(timezone == 0); pd(daylight); eol(); }
int main(void) {
    static char x[] = "XYZ";

    zone();
    setenv("TZ", "EST5EDT", 1); tzset(); zone();
    tzname[0] = x; tzname[1] = x; timezone = -3600; daylight = 1; zone();
    tzset(); zone();
    return 0;
}
