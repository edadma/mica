// A repeated subexpression whose body holds a minimal repetition takes the mirror rule: its iterations
// are compared from the first, each by its own subpatterns in order (POSIX.1-2024 XBD 9.1), so the
// first iteration's minimal part is the shortest the whole match allows (XBD 9.4.6), then the second's,
// and so on. A minimal repetition whose body holds none takes the shortest span and, within it, the
// longest iterations from the first. An empty iteration not needed for the least count is not added
// (XBD 9.3.6), so an iteration that matches something is better than none, and one empty iteration
// is kept only where nothing else matches. ("?\?" keeps C from reading a trigraph.)
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
#define M (REG_EXTENDED | REG_MINIMAL)
int main(void) {
    t("(a*b*)*?c", E, "abc", 0);
    t("(a*b*)*c", M, "abc", 0);
    t("(a|ab)*?c", E, "abc", 0);
    t("(a|ab)*?c", E, "aabc", 0);
    t("(a|ab)*?(b*)c", E, "abbc", 0);
    t("(a*?){2}", E, "aaa", 0);
    t("(a*?){2}b", E, "aab", 0);
    t("(a*){2}", M, "aaa", 0);
    t("((a{1,2}?)b?)*", E, "aaab", 0);
    t("((a{1,2})b?)*?c", E, "aaaabc", 0);
    t("((a{1,2}?)b?)*?c", E, "aaaabc", 0);
    t("(a?\?)*", E, "a", 0);
    t("(a*?)*", E, "b", 0);
    t("(a?\?){2,3}", E, "a", 0);
    // alternatives ending an iteration together, the one where (a) takes part the better; a minimal
    // repetition taking no iteration; a history of ends beside one under the mirror rule
    t("(((a)|.)c*?){2}", E, "aa", 0);
    t("([ab]+?){0,2}?.[ab]", E, "cab", 0);
    t("(a|ab|b)*(c*?){2}", E, "ab", 0);
    // a repetition of a repetition whose body is minimal: two ways through the copies end an iteration
    // at one position, and the state machine compares the two new iterations themselves; the whole
    // match is still the longest, the repetitions covering [0,1] so that (.) takes the second a
    t("a?\?++()(.)", E, "aa", 0);
    t("(a?\?+)+()(.)", E, "aa", 0);
    t("((a?\?)+)+(.)", E, "aa", 0);
    t("a?\?++(.)", E, "aa", 0);
    t1("(a{1,2}?){2}\\1", E, "aaaa", 0);
    t1("(a{1,2}?){2}\\1$", E, "aaaa", 0);
    return 0;
}
