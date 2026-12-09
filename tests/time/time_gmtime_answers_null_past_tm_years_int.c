// gmtime answers NULL when the year does not fit tm_year's int: the last second of year 34667 is
// tm_year 32767, the next one past a 16-bit int; a 32-bit int reaches the last second of year
// 2147485547. localtime answers the same as gmtime, in the same structure.
#include "test.h"
#include "time_time_prelude.h"
int main(void) {
    time_t t = 1000000000000000LL;
    gm(1031849193599LL); gm(1031849193600LL); gm(1000000000000000LL);
    gm(67768036191676799LL); gm(67768036191676800LL); gm(LLONG_MAX); gm(LLONG_MIN);
    pd(localtime(&t) == gmtime(&t)); t = 0; pd(localtime(&t) == gmtime(&t)); ptm(localtime(&t)); nl();
    return 0;
}
