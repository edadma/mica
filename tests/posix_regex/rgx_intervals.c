// Intervals, POSIX.1-2024 XBD 9.3.6 and 9.4.6: {m}, {m,}, {m,n} with m <= n <= RE_DUP_MAX (255 here);
// {0} matches the null string and leaves the subexpression unset. Past RE_DUP_MAX, n < m, or no m
// ("{,2}", which POSIX leaves undefined) is REG_BADBR (10); an interval with no closing brace is
// REG_EBRACE (9); one with nothing before it REG_BADRPT (13), in a BRE too. "a{1}{2}" repeats the
// repetition. In a BRE the braces are "\{" and "\}", and '{' alone is an ordinary character.
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
static char s[300];
int main(void) {
    t("a{0}b", E, "ab", 0);
    t("a{0,0}b", E, "ab", 0);
    t("(a){0}", E, "a", 0);
    t("a{1,1}", E, "aa", 0);
    t("a{0,}", E, "aaa", 0);
    t("a{2,}", E, "a", 0);
    t("a{1}{2}", E, "aaa", 0);
    t("(ab){1,2}", E, "ababab", 0);
    memset(s, 'a', 256);
    t("a{255}", E, s, 0);
    t("a{0,255}", E, s, 0);
    t("a{256}", E, s, 0);
    t("a{0,256}", E, s, 0);
    t("a{99999}", E, s, 0);
    t("a{,2}", E, "aa", 0);
    t("a{3,2}", E, "aaa", 0);
    t("a{x}", E, "a", 0);
    t("a{1x}", E, "a", 0);
    t("a{1,2,3}", E, "a", 0);
    t("a{", E, "a", 0);
    t("a{1", E, "a", 0);
    t("a{1,", E, "a", 0);
    t("a{1,2", E, "a", 0);
    t("{1}a", E, "a", 0);
    t("(|{1})", E, "a", 0);
    // a BRE
    t("a\\{2\\}", 0, "aaa", 0);
    t("a\\{1,\\}", 0, "aaa", 0);
    t("\\(a\\)\\{0\\}b", 0, "ab", 0);
    t("a\\{,2\\}", 0, "a", 0);
    t("a\\{2,1\\}", 0, "a", 0);
    t("a\\{1}", 0, "a", 0);
    t("a\\{1", 0, "a", 0);
    t("a\\{1\\", 0, "a", 0);
    t("a\\{1\\x", 0, "a", 0);
    t("\\{1\\}a", 0, "a", 0);
    t("a{1}", 0, "a{1}", 0);
    return 0;
}
