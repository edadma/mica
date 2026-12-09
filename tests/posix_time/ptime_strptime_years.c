// The years: %Y of four digits at most, a sign before it, leading zeros, and a width that lets more;
// %C and %y together in either order, %C alone the century's year 00, %y alone 1969 to 2068 at its
// edges, a sign before %C making the year negative, %Y after %C making the year alone and %C after
// %Y the century's; %F's year of any width, and a width over the whole of %F (POSIX.1-2024 strptime).
#include "test.h"
#include "posix_prelude.h"
#include "time_prelude.h"
int main(void) {
    tr("0099", "%Y"); tr("12345", "%Y"); tr("-50", "%Y"); tr("+2024", "%Y"); tr("012345", "%6Y");
    tr("19", "%C"); tr("20 24", "%C %y"); tr("24 20", "%y %C"); tr("68", "%y"); tr("69", "%y"); tr("00", "%y"); tr("99", "%y");
    tr("-1 05", "%C %y"); tr("+20 24", "%C %y"); tr("19 2024", "%C %Y"); tr("2024 19", "%Y %C");
    tr("2024-02-29", "%F"); tr("12345-1-2", "%F"); tr("-50-01-02", "%F"); tr("2024-2-29", "%8F"); tr("2024-02-29", "%7F"); tr("2024/02/29", "%F");
    return 0;
}
