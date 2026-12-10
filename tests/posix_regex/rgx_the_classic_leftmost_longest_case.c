// The classic case of POSIX's leftmost-longest rule: "(a|ab)(c|bcd)(d*)" against "abcd". The whole
// match is the longest, (0,4); then \1 is the longest that allows, "ab" (0,2), which leaves \2 "c"
// (2,3) and \3 "d" (3,4), and not "a" then "bcd" (0,1) (1,4) (4,4), which a matcher taking the first
// alternative that works gives. Run on the state machine, regexec's own choice for a pattern without a
// back-reference, and on the backtracker (eflags 0x200, a bit src/regex/__regex.h keeps for tests).
#include "test.h"
#include <regex.h>
static void run(const regex_t *r, int ef) {
    regmatch_t m[4];
    int i;
    pd(regexec(r, "abcd", 4, m, ef));
    for (i = 0; i < 4; i++) { pd(m[i].rm_so); pd(m[i].rm_eo); }
    nl();
}
int main(void) {
    regex_t r;
    pd(regcomp(&r, "(a|ab)(c|bcd)(d*)", REG_EXTENDED)); pu((uint16_t)r.re_nsub); nl();
    run(&r, 0);
    run(&r, 0x200);
    regfree(&r);
    return 0;
}
