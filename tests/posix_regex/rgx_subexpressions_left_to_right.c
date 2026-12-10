// POSIX.1-2024 XBD 9.1: consistent with the whole match being the longest, each subexpression from left
// to right the longest possible; a null string is longer than no match at all.
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
int main(void) {
    t("(a*)(a*)", E, "aa", 0);
    t("(a*)(a*)(a*)", E, "aa", 0);
    t("(a*)(ab)*(b*)", E, "abb", 0);
    t("(a|ab)*(b*)", E, "abb", 0);
    t("x(a|ab)*(b*)y", E, "xabbby", 0);
    t("(a*)(a|b)(b*)", E, "abb", 0);
    t("(.*)(.*)", E, "ab", 0);
    t("(ab|a)(c|bcd)(d*)", E, "abcd", 0);
    t("((a*)(a*))(a*)", E, "aaa", 0);
    t("\\(a*\\)\\(a*\\)", 0, "aa", 0);
    return 0;
}
