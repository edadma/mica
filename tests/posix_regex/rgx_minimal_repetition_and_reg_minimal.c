// POSIX.1-2024 XBD 9.4.6: a duplication followed by '?' takes the shortest match, including the null
// one; under REG_MINIMAL every duplication does, and a '?' after one gives the longest again. A minimal
// repetition comes before the length of the match holding it: 9.4.6's ".*?c" stops at the first c, and
// XBD 9.1's "(.*?).*" gives \1 empty. Making a part a subexpression changes nothing: "(a)(.*?)c"
// stops at the first c as "a(.*?)c" does. Parts before the last minimal repetition are each, from
// left to right, the longest (or shortest) the ones before them allow, and only then is the whole
// the longest. In a BRE '?' is an ordinary character and REG_MINIMAL changes nothing.
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
#define M (REG_EXTENDED | REG_MINIMAL)
int main(void) {
    t("(.*?).*", E, "abcdef", 0);
    t(".*?c", E, "abc abc", 0);
    t(".*c", E, "abc abc", 0);
    t("a(.*?)c", E, "abc abc", 0);
    t("(a)(.*?)c", E, "abc abc", 0);
    t("((a)(.*?)c)", E, "abc abc", 0);
    t("a+?", E, "aaa", 0);
    t("a*?", E, "aaa", 0);
    t("a??b", E, "ab", 0);
    t("a{2,4}?", E, "aaaaa", 0);
    t("(a{0,2}?)(a*)", E, "aaa", 0);
    t("(a+?)(a+)", E, "aaaa", 0);
    t("(a|ab)(bcd)??", E, "abcd", 0);
    t("(a|ab)(c|bcd)?\?(d*)", E, "abcd", 0); // "?\?" as "??(" is a trigraph
    t("(a*?)(ab)?b?", E, "aabb", 0);
    // REG_MINIMAL
    t("a*", M, "aaa", 0);
    t("a*?", M, "aaa", 0);
    t("(a+)(a+)", M, "aaaa", 0);
    t("(a+?)(a+)", M, "aaaa", 0);
    t("(a|ab)(bcd)?", M, "abcd", 0);
    t("(a|ab)(bcd)??", M, "abcd", 0);
    t("(a|ab)(c|bcd)?(d*)", M, "abcd", 0);
    t("(a*)(ab)?b?", M, "aabb", 0);
    t("x.{1,3}y", M, "xaybyy", 0);
    // a BRE
    t("a*", REG_MINIMAL, "aaa", 0);
    t("a*?", 0, "aa?", 0);
    t("a\\{1,2\\}?", REG_MINIMAL, "aa?", 0);
    return 0;
}
