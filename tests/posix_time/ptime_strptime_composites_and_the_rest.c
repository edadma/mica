// The composite conversions in the "C" locale (%c, %D, %x, %T, %X, %r, %R), %I with %p and alone, %p
// alone, white space (%n, %t, a space of format: any run, none included), ordinary characters and
// %%, the conversions that read and set nothing (%U, %W, %V, %g, %G, %z) and their refusals, %Z, %s,
// the modifiers where POSIX names them and refused elsewhere, a conversion POSIX does not name, a
// format ending in '%', and an empty format (POSIX.1-2024 strptime).
#include "test.h"
#include "posix_prelude.h"
#include "time_prelude.h"
int main(void) {
    tr("Thu Feb 29 12:34:56 2024", "%c"); tr("02/29/24", "%D"); tr("02/29/24", "%x"); tr("12:34:56", "%T"); tr("12:34:56", "%X");
    tr("01:02:03 PM", "%r"); tr("12:00:00 am", "%r"); tr("12:00:00 PM", "%r"); tr("23:59", "%R"); tr("12", "%I"); tr("11", "%I"); tr("PM", "%p"); tr("XM", "%p");
    tr("a \t\n b", "a%nb"); tr("ab", "a%tb"); tr("a  b", "a b"); tr("2024/02", "%Y-%m"); tr("%5", "%%%d"); tr("x", "%%");
    tr("53 00 01 99 2024 +0530", "%U %W %V %g %G %z"); tr("54", "%U"); tr("00", "%V"); tr("+05", "%z"); tr("0530", "%z"); tr("+0560", "%z");
    tr("utc", "%Z"); tr("GMT", "%Z"); tr("EST", "%Z"); tr("1709210096", "%s"); tr("-1", "%s");
    tr("24", "%Ey"); tr("12", "%OH"); tr("12", "%EH"); tr("Feb", "%Ob"); tr("x", "%q"); tr("5", "%"); tr("abc", "");
    return 0;
}
