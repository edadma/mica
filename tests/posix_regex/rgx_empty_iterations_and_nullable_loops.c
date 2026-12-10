// POSIX.1-2024 XBD 9.3.6: a repeated subexpression matches the null string only when that is its only
// match, so "(a*)*" against "b" gives \1 (0,0), and against "aa" one iteration of "aa", not a second,
// empty one. A loop whose iteration was empty is left. "(a*)*b" against a run of a's with no b: the
// state machine answers REG_NOMATCH in time linear in the string; the backtracker, which tries every
// way, gives up past its bound of steps with REG_ESPACE (12). A repetition of a repetition repeats it.
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
int main(void) {
    t("(a*)*", E, "b", 0);
    t("(a*)*", E, "aa", 0);
    t("(a*)+", E, "b", 0);
    t("(a*)+", E, "aa", 0);
    t("(a|)*", E, "aa", 0);
    t("()*", E, "x", 0);
    t("(a*)*b", E, "aaaaaaaaaaaaaaaaaaaaaaaa", 0);
    t("(a*)*b", E, "aab", 0);
    t("a**", E, "aaa", 0);
    t("a+*", E, "aaa", 0);
    t("a**", 0, "aaa", 0);
    t("((a*)*)*", E, "aa", 0);
    t("(a*)*(b)", E, "ab", 0);
    t("(a?)*", E, "aa", 0);
    t("(|a)+", E, "a", 0);
    t("\\(a*\\)*", 0, "b", 0);
    return 0;
}
