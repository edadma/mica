// A repeated subexpression's iterations are subpatterns, matched from left to right, each the longest
// the whole match allows (POSIX.1-2024 XBD 9.1): of two matches as long, the one whose first iteration
// ends later is the better, then the second, and so on; the last iteration is what is reported. Where
// the iterations end alike, fewer is better (XBD 9.3.6: an empty iteration is not added). A minimal
// repetition (XBD 9.4.6) takes the shortest span, and within it the same rule; a repetition whose body
// holds a minimal one takes that one shortest first, and so its earlier iterations are the shortest.
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
int main(void) {
    t("(a{1,2}){2}", E, "aaa", 0);
    t("(a*){2}", E, "aaa", 0);
    t("(a*)+", E, "aa", 0);
    t("(a|ab|c|bcd|d)*", E, "abcd", 0);
    t("(ab|a)*b?", E, "abab", 0);
    t("((a|ab)(c|bcd))*", E, "abcabcd", 0);
    t("(a{1,2}){2,3}", E, "aaaa", 0);
    t("(a{2,3})*?$", E, "aaaaa", 0);
    t("(a{1,2}?){2}", E, "aaa", 0);
    t("(a{1,2}){2}", E | REG_MINIMAL, "aaa", 0);
    t("\\(a\\{1,2\\}\\)\\{2\\}", 0, "aaa", 0);
    t1("\\(a\\{1,2\\}\\)\\{2\\}\\1a*", 0, "aaaaa", 0);
    t1("\\(a\\{1,2\\}\\)\\{2\\}\\1", 0, "aaaa", 0);
    return 0;
}
