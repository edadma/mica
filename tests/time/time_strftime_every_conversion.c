// Every conversion of C99 §7.23.3.5 on 2024-02-29 13:05:09, a Thursday, in the "C" locale (p7), %z
// and %Z UTC's; each E and O modifier p4 allows is ignored.
#include "test.h"
#include "time_time_prelude.h"
int main(void) {
    struct tm t = mk(124, 1, 29, 13, 5, 9, 0);
    char b[256];
    mktime(&t);
    pll(strftime(b, sizeof b, "%a|%A|%b|%B|%c|%C|%d|%D|%e|%F|%g|%G|%h|%H|%I|%j|%m|%M|%n|%p|%r|%R|%S|%t|%T|%u|%U|%V|%w|%W|%x|%X|%y|%Y|%z|%Z|%%", &t)); ps(b); nl();
    pll(strftime(b, sizeof b, "%Ec|%EC|%Ex|%EX|%Ey|%EY|%Od|%Oe|%OH|%OI|%Om|%OM|%OS|%Ou|%OU|%OV|%Ow|%OW|%Oy", &t)); ps(b); nl();
    return 0;
}
