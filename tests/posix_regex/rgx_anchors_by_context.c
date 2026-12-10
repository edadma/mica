// Anchors, POSIX.1-2024 XBD 9.3.8 and 9.4.9. In a BRE '^' anchors only first in the pattern or after
// "\(" (and, here, "\|"), '$' only last or before "\)" (or "\|"); elsewhere each is the character,
// and "^*" is the anchor and a '*'. In an ERE both anchor anywhere, so "a^b" and "a$b" never match;
// "^*" is REG_BADRPT (13).
#include "test.h"
#include "regex_prelude.h"
#define E REG_EXTENDED
int main(void) {
    t("a^b", 0, "a^b", 0);
    t("a$b", 0, "a$b", 0);
    t("$a", 0, "$a", 0);
    t("a$\\.", 0, "a$.", 0);
    t("^^", 0, "^", 0);
    t("^*", 0, "*", 0);
    t("^*", 0, "a*", 0);
    t("\\(^a\\)", 0, "a", 0);
    t("\\(^a\\)", 0, "ba", 0);
    t("x\\(^a\\)", 0, "xa", 0);
    t("\\(a$\\)", 0, "ab", 0);
    t("\\(a$\\)", 0, "ba", 0);
    t("a\\{1\\}$", 0, "aa", 0);
    t("^a\\|^b", 0, "b", 0);
    t("a$\\|b", 0, "ab", 0);
    t("a^b", E, "a^b", 0);
    t("a$b", E, "a$b", 0);
    t("(^a)", E, "a", 0);
    t("(^a)", E, "ba", 0);
    t("(a|^b)c", E, "bc", 0);
    t("(a|^b)c", E, "abc", 0);
    t("a$|b", E, "ab", 0);
    t("(a$)", E, "ba", 0);
    t("^$", E, "", 0);
    t("$^", E, "", 0);
    t("x$", E, "x\n", 0);
    t("^*", E, "*", 0);
    t("a|$+", E, "a", 0);
    return 0;
}
