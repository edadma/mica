// The epoch and the second before it, a day's last second and the next, 2038-01-19 03:14:07 and the
// second after (past 32 bits) and 1901-12-13 (below them), the leap day of 2000 and the day after,
// 1900-03-01 and 2100-03-01 (no leap day in either year), 2024-02-29 and 2024-12-31 (day 365),
// 2023-12-31's last second, 0001-01-01 and the day before it, in year 0, a leap year.
#include "test.h"
#include "time_time_prelude.h"
int main(void) {
    gm(0); gm(-1); gm(86399); gm(86400); gm(2147483647LL); gm(2147483648LL); gm(-2147483648LL);
    gm(951782400); gm(951868800); gm(-2203891200LL); gm(4107542400LL); gm(1709164800); gm(1735603200);
    gm(1704067199); gm(-62135596800LL); gm(-62135596801LL);
    return 0;
}
