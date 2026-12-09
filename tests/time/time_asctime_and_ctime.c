// asctime writes C99 §7.23.3.1's format, a one-digit day after two spaces and a year of any width;
// ctime is asctime of localtime, NULL where gmtime is. A field outside its range is written in full
// and a day or month with no name as "???" (`docs/libc.md` § Time).
#include "test.h"
#include "time_time_prelude.h"
static void at(struct tm t) { mktime(&t); ps(asctime(&t)); }
int main(void) {
    time_t t = 0;
    struct tm odd = mk(-1901, -1, 7, 25, -3, 100, 0);
    ps(ctime(&t)); t = -1; ps(ctime(&t));
    at(mk(73, 8, 16, 1, 3, 52, 0)); at(mk(0, 0, 1, 0, 0, 0, 0)); at(mk(8099, 11, 31, 23, 59, 59, 0));
    at(mk(8100, 0, 1, 0, 0, 0, 0)); at(mk(-1900, 0, 9, 0, 0, 0, 0));
    odd.tm_wday = 7; ps(asctime(&odd));
    t = 1000000000000000LL; ps(ctime(&t) ? "S\n" : "N\n");
    return 0;
}
