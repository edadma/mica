// mktime answers -1 and leaves the structure untouched when the normalized year does not fit tm_year's
// int: a 13th month of the last representable year, or one second past it.
#include "test.h"
#include "time_time_prelude.h"
static void mt(struct tm t) { pll(mktime(&t)); ptm(&t); nl(); }
int main(void) {
    mt(mk(INT_MAX, 12, 1, 0, 0, 0, 1)); mt(mk(INT_MAX, 11, 31, 23, 59, 60, 1)); mt(mk(INT_MAX, 11, 31, 23, 59, 59, 1));
    mt(mk(INT_MIN, 0, 1, 0, 0, 0, 1)); mt(mk(INT_MIN, -1, 1, 0, 0, 0, 1));
    return 0;
}
