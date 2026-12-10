// POSIX.1-2024 regexec: a subexpression that took part in a match several times reports the last time;
// one that took no part in the last iteration of the repetition holding it reports -1 (each iteration
// starts with the subexpressions within it unset), though it matched in an earlier one.
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
int main(void) {
    t("(a|b)*", E, "ab", 0);
    t("([ab])+", E, "ab", 0);
    t("((a)|b)*", E, "ab", 0);
    t("((a)|b)+", E, "ba", 0);
    t("(a+|b+)*", E, "aabba", 0);
    t("(.)*", E, "abc", 0);
    t("((.)(.))*", E, "abcde", 0);
    t("(ab){2,3}", E, "ababababab", 0);
    t("((a)|(b))*", E, "ab", 0);
    t("(a(b)?)+", E, "aba", 0);
    t("\\(\\(a\\)\\|b\\)*", 0, "ab", 0);
    return 0;
}
