// Numbers and names: every numeric conversion at its edges and past them, leading zeros and white
// space before a number, at most the digits of the range's largest value, an explicit width, the
// names whole or in three letters in either case, and the fields no conversion names left as they
// were (POSIX.1-2024 strptime).
#include "test.h"
#include "posix_prelude.h"
#include "time_prelude.h"
int main(void) {
    tr("2024-02-29 12:34:56", "%Y-%m-%d %H:%M:%S"); tr("5", "%d"); tr(" 5", "%e"); tr("007", "%d"); tr("123", "%2d"); tr("0005", "%04d");
    tr("32", "%d"); tr("0", "%d"); tr("24", "%H"); tr("23", "%H"); tr("60", "%M"); tr("60", "%S"); tr("61", "%S"); tr("13", "%m"); tr("00", "%m");
    tr("366", "%j"); tr("367", "%j"); tr("0", "%j"); tr("7", "%u"); tr("1", "%u"); tr("0", "%u"); tr("6", "%w"); tr("7", "%w");
    tr("thursday", "%A"); tr("THU", "%a"); tr("Thurs", "%a"); tr("sePTember", "%B"); tr("Sep", "%b"); tr("dec", "%h"); tr("May", "%b"); tr("Ju", "%b");
    tr("x", "%a"); tr("  2024", "%Y");
    return 0;
}
